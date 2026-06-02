# Raspberry Pi + Node-RED Energy Monitor

This project implements a standalone IoT-style energy monitoring dashboard for Node-RED.
It uses the public NESO Carbon Intensity API, so it can run on a Raspberry Pi without
extra sensors or API keys.

## What It Monitors

- Current grid carbon intensity in gCO2/kWh
- Current electricity generation mix
- Next 24 hours of carbon-intensity forecast data
- Renewable and low-carbon generation share

## Derived Outputs

The flow does more than show raw data. It calculates:

- Carbon-risk level
- Low-carbon index from 0 to 100
- Best flexible-load window in the next 24 hours
- Estimated CO2 saving per shifted 1 kWh load
- Actionable energy decision: run now, delay, or monitor
- Alert notification for high-risk or unavailable data
- Interactive Eco Quest score for user-selected appliance and kWh load
- AI Coach outputs from lightweight ML anomaly detection and an embedded neural network

## Rubric Alignment

| Criterion | Evidence in the project |
| --- | --- |
| IoT System Design and Architecture | The dashboard includes an architecture panel showing Raspberry Pi, Node-RED, NESO cloud API, HTTPS REST communication, processing function nodes, Dashboard 2.0, and the low-carbon flexible-load monitoring purpose. |
| Data Source and Communication | The flow calls three reliable public API endpoints and displays protocol, endpoint, HTTP status, latency, record count, refresh interval, and last update time. |
| Data Repurposing and Processing Logic | Raw carbon-intensity and generation data are transformed into risk level, low-carbon index, renewable share, low-carbon supply, best load window, CO2 saving per shifted kWh, AI recommendation, and alert state. |
| Dashboard and Monitoring Function | The dashboard shows raw data snapshot, processed metrics, AI Coach, trend chart, generation mix, communication status, decision support, and high-risk/unavailable-data notifications. |

## AI Coach

The flow includes a no-dependency ML/DL module that runs inside Node-RED Function
nodes on the Raspberry Pi:

- ML layer: anomaly score from forecast volatility, z-score distance, renewable
  share, and low-carbon supply.
- Deep learning layer: fixed-weight feed-forward neural network with 8 input
  features, 5 hidden neurons, and 4 outputs.
- Outputs: shift probability, carbon risk probability, challenge difficulty,
  AI confidence, model classification, AI badge, and game-style coach message.

The AI output is displayed in the `AI Coach` dashboard group and is also used by
`Eco Quest` to adjust quest points, challenge difficulty, and claim notifications.

## Interactive Eco Quest

The dashboard includes an interactive what-if planner:

- Choose a flexible load, such as EV charging, washer, dishwasher, heat pump, or custom load.
- Adjust the load size in kWh.
- Compare running now with the best low-carbon forecast window.
- Claim a challenge to receive a feedback notification and track accepted challenges.

This makes the monitoring result more engaging while still being grounded in the live
carbon-intensity data and the derived best-window calculation.

## Requirements

- Node-RED running on Raspberry Pi, desktop, or server
- Dashboard 2.0 package:

```sh
npm install @flowfuse/node-red-dashboard
```

You can also install it from Node-RED's Palette Manager by searching for
`@flowfuse/node-red-dashboard`.

## Run

1. Open Node-RED.
2. Import `flows.json`.
3. Deploy the flow.
4. Open:

```text
http://<raspberry-pi-ip>:1880/dashboard/energy
```

For local testing, use:

```text
http://localhost:1880/dashboard/energy
```

## Test Checklist

- Click the manual refresh inject node.
- Confirm the debug sidebar shows a `status: ok` derived output.
- Confirm the dashboard shows architecture, API communication status, raw data,
  gauges, AI Coach, risk text, forecast chart, generation mix, best load window,
  processing logic, and recommendation.
- Confirm the AI Coach shows shift probability, anomaly score, AI badge, model
  card, and feature values.
- Change the Eco Quest appliance and kWh slider, then click `Claim challenge`.
  Confirm the CO2 saving, AI difficulty, quest points, and notification update.
- Temporarily break one API URL to confirm the unavailable-data notification appears.

## Data Source

- NESO Carbon Intensity API base URL: `https://api.carbonintensity.org.uk`
- Current intensity endpoint: `/intensity`
- Generation mix endpoint: `/generation`
- 24h forecast endpoint: `/intensity/{from}/fw24h`
