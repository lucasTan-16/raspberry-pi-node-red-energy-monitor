const { spawn } = require("node:child_process");
const fs = require("node:fs");
const path = require("node:path");

const cwd = path.resolve(__dirname, "..");
const port = process.argv[2] || "1881";
const stdout = fs.openSync(path.join(cwd, `node-red-detached-${port}.log`), "a");
const stderr = fs.openSync(path.join(cwd, `node-red-detached-${port}.err.log`), "a");
const nodeRedScript = path.join(cwd, "node_modules", "node-red", "red.js");
const flowsFile = path.join(cwd, "flows.json");

const child = spawn(process.execPath, [nodeRedScript, "--userDir", cwd, "--port", port, flowsFile], {
  cwd,
  detached: true,
  stdio: ["ignore", stdout, stderr],
  windowsHide: true,
});

child.unref();
console.log(child.pid);
