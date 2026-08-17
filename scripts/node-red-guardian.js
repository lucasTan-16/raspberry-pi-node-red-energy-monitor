#!/usr/bin/env node
"use strict";

const http = require("node:http");
const { spawn, execFile } = require("node:child_process");

const separator = process.argv.indexOf("--");
if (separator < 0 || separator === process.argv.length - 1) {
    console.error("usage: node-red-guardian.js -- <node-red command> [arguments...]");
    process.exit(2);
}

const command = process.argv[separator + 1];
const commandArguments = process.argv.slice(separator + 2);
const healthUrl = process.env.ENERGY_HEALTH_URL || "http://127.0.0.1:1880/energy-monitor/healthz";
const watchdogUsec = Number(process.env.WATCHDOG_USEC || 30000000);
const checkIntervalMs = Math.max(1000, Math.min(10000, Math.floor(watchdogUsec / 3000)));
const maxFailures = Math.max(1, Number(process.env.ENERGY_HEALTH_FAILURES || 3));
const requestTimeoutMs = Math.max(500, Number(process.env.ENERGY_HEALTH_TIMEOUT_MS || 2500));

let stopping = false;
let forcedFailure = false;
let child;

function sleep(milliseconds) {
    return new Promise((resolve) => setTimeout(resolve, milliseconds));
}

function systemdNotify(argumentsList) {
    if (!process.env.NOTIFY_SOCKET) {
        return Promise.resolve();
    }
    return new Promise((resolve, reject) => {
        execFile("/usr/bin/systemd-notify", [`--pid=${process.pid}`, ...argumentsList], (error) => {
            if (error) {
                reject(error);
            } else {
                resolve();
            }
        });
    });
}

function checkHealth() {
    return new Promise((resolve) => {
        let settled = false;
        const finish = (healthy) => {
            if (!settled) {
                settled = true;
                resolve(healthy);
            }
        };
        const request = http.get(healthUrl, { timeout: requestTimeoutMs }, (response) => {
            response.resume();
            finish(response.statusCode >= 200 && response.statusCode < 300);
        });
        request.on("timeout", () => {
            request.destroy();
            finish(false);
        });
        request.on("error", () => finish(false));
    });
}

function stopChild(signal = "SIGTERM") {
    if (child && child.exitCode === null && child.signalCode === null) {
        child.kill(signal);
    }
}

async function monitor() {
    let ready = false;
    let consecutiveFailures = 0;

    while (!stopping && child.exitCode === null && child.signalCode === null) {
        const healthy = await checkHealth();
        if (healthy) {
            consecutiveFailures = 0;
            try {
                if (!ready) {
                    ready = true;
                    await systemdNotify(["--ready", `--status=Node-RED healthy at ${healthUrl}`]);
                    console.log(`guardian: Node-RED is ready (${healthUrl})`);
                } else {
                    await systemdNotify(["--watchdog", "--status=Node-RED health check passed"]);
                }
            } catch (error) {
                console.error(`guardian: systemd notification failed: ${error.message}`);
            }
        } else {
            consecutiveFailures += 1;
            console.error(`guardian: health check failed (${consecutiveFailures}/${maxFailures})`);
            if (ready && consecutiveFailures >= maxFailures) {
                forcedFailure = true;
                stopping = true;
                console.error("guardian: Node-RED is unhealthy; requesting a supervised restart");
                stopChild("SIGTERM");
                setTimeout(() => stopChild("SIGKILL"), 5000).unref();
                break;
            }
        }
        await sleep(checkIntervalMs);
    }
}

child = spawn(command, commandArguments, {
    env: process.env,
    stdio: "inherit",
    windowsHide: true
});

child.on("error", (error) => {
    console.error(`guardian: failed to start Node-RED: ${error.message}`);
    process.exit(1);
});

child.on("exit", (code, signal) => {
    if (signal) {
        console.error(`guardian: Node-RED exited after ${signal}`);
    } else {
        console.error(`guardian: Node-RED exited with code ${code}`);
    }
    process.exit(forcedFailure ? 1 : (code ?? 1));
});

for (const signal of ["SIGTERM", "SIGINT", "SIGHUP"]) {
    process.on(signal, () => {
        stopping = true;
        stopChild(signal === "SIGHUP" ? "SIGTERM" : signal);
    });
}

monitor().catch((error) => {
    forcedFailure = true;
    console.error(`guardian: monitor failed: ${error.stack || error.message}`);
    stopChild("SIGTERM");
});
