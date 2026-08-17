const fs = require("node:fs");

const path = "flows.json";
const flows = JSON.parse(fs.readFileSync(path, "utf8"));
const inject = flows.find((node) => node.id === "inject_refresh");

if (!inject) {
  throw new Error("inject_refresh not found");
}

const fetchId = "fn_fetch_neso_bundle";
const fetchCode = `const base = "https://api.carbonintensity.org.uk";
const rounded = new Date();
rounded.setUTCSeconds(0, 0);
rounded.setUTCMilliseconds(0);
rounded.setUTCMinutes(rounded.getUTCMinutes() < 30 ? 0 : 30);
const from = rounded.toISOString().slice(0, 16) + "Z";
const requestStartedAt = Date.now();

function countRecords(body) {
    if (Array.isArray(body && body.data)) {
        return body.data.length;
    }
    return body && body.data ? 1 : 0;
}

async function request(topic, endpoint) {
    const url = base + endpoint;
    const started = Date.now();
    return new Promise((resolve, reject) => {
        const req = https.request(url, {
            method: "GET",
            headers: { Accept: "application/json" },
            timeout: 15000
        }, (response) => {
            let text = "";
            response.setEncoding("utf8");
            response.on("data", (chunk) => {
                text += chunk;
            });
            response.on("end", () => {
                let body = {};
                try {
                    body = text ? JSON.parse(text) : {};
                } catch (error) {
                    reject(new Error(topic + " returned non-JSON data: " + text.slice(0, 120)));
                    return;
                }
                if (response.statusCode < 200 || response.statusCode >= 300) {
                    reject(new Error(topic + " returned HTTP " + response.statusCode));
                    return;
                }
                resolve({
                    body,
                    statusCode: response.statusCode,
                    ok: true,
                    endpoint,
                    url,
                    method: "GET",
                    protocol: "HTTPS REST API",
                    requestFrom: from,
                    receivedAt: new Date().toISOString(),
                    latencyMs: Date.now() - started,
                    recordCount: countRecords(body)
                });
            });
        });

        req.on("timeout", () => {
            req.destroy(new Error(topic + " request timed out"));
        });
        req.on("error", (error) => {
            reject(new Error(topic + " request failed: " + [
                error.name || "Error",
                error.code || "",
                error.errno || "",
                error.syscall || "",
                error.address || "",
                error.port || "",
                error.message || ""
            ].filter(Boolean).join(" ")));
        });
        req.end();
    });
}

Promise.all([
    request("intensity", "/intensity"),
    request("generation", "/generation"),
    request("forecast", "/intensity/" + from + "/fw24h")
]).then((results) => {
    msg.topic = "energy.api.bundle";
    msg.payload = {
        intensity: results[0],
        generation: results[1],
        forecast: results[2]
    };
    msg.requestStartedAt = requestStartedAt;
    node.status({ fill: "green", shape: "dot", text: "API ok " + new Date().toLocaleTimeString() });
    node.send(msg);
    node.done();
}).catch((error) => {
    node.status({ fill: "red", shape: "ring", text: error.message.slice(0, 32) });
    node.error(error, msg);
    node.done();
});

return;`;

let fetchNode = flows.find((node) => node.id === fetchId);
if (!fetchNode) {
  fetchNode = {
    id: fetchId,
    type: "function",
    z: "tab_energy_monitor",
    name: "Fetch NESO API bundle",
    func: fetchCode,
    outputs: 1,
    timeout: 0,
    noerr: 0,
    initialize: "",
    finalize: "",
    libs: [{ var: "https", module: "https" }],
    x: 530,
    y: 140,
    wires: [["fn_derive_metrics"]],
  };
  const buildIndex = flows.findIndex((node) => node.id === "fn_build_requests");
  flows.splice(buildIndex >= 0 ? buildIndex + 1 : flows.length, 0, fetchNode);
} else {
  fetchNode.func = fetchCode;
  fetchNode.outputs = 1;
  fetchNode.libs = [{ var: "https", module: "https" }];
  fetchNode.wires = [["fn_derive_metrics"]];
}

inject.wires = [[fetchId]];

fs.writeFileSync(path, JSON.stringify(flows, null, 2));
console.log(`patched ${path} with ${fetchId}`);
