const fs = require("node:fs");

const path = "flows.json";
const flows = JSON.parse(fs.readFileSync(path, "utf8"));

function replaceAll(value, replacements) {
  let next = value;
  for (const [from, to] of replacements) {
    next = next.split(from).join(to);
  }
  return next;
}

const copyReplacements = [
  [
    "The local gemma3:1b model is not available, so I am using the dashboard fallback. Fresh energy data is currently unavailable. Please refresh the flow before starting any flexible load.",
    "Fresh energy data is currently unavailable. Please refresh the dashboard before starting any flexible load.",
  ],
  [
    "The local gemma3:1b model is not available, so I am using the dashboard fallback. ",
    "Eco Quest AI checked the dashboard. ",
  ],
  [
    "The local gemma3:1b model is not available, so I am using the dashboard fallback.",
    "Eco Quest AI checked the dashboard.",
  ],
  [
    "The local gemma3:1b model is not available, so I am using the dashboard fallback. Please refresh the energy data and try again.",
    "Eco Quest AI could not produce a reliable answer. Please refresh the energy data and try again.",
  ],
  ["Project AI fallback", "Eco Quest AI"],
  ["Fallback project AI active", "Eco Quest AI active"],
  ["Gemma 3 1B ready", "Eco Quest AI ready"],
  ["Thinking with Gemma 3 1B...", "Thinking with Eco Quest AI..."],
  ["Gemma 3 1B response", "Eco Quest AI response"],
];

for (const node of flows) {
  if (typeof node.func === "string") {
    node.func = replaceAll(node.func, copyReplacements);
  }
  if (typeof node.format === "string") {
    node.format = replaceAll(node.format, copyReplacements);
  }
  if (node.name === "Build Gemma chatbot context") {
    node.name = "Build chatbot context";
  }
  if (node.name === "POST gemma3:1b chat") {
    node.name = "POST local AI chat";
  }
}

fs.writeFileSync(path, JSON.stringify(flows, null, 2));
console.log("patched chatbot copy in flows.json");
