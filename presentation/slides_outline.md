# PPT Outline: Raspberry Pi and Node-RED Energy Monitor

## Slide 1

**Slide title:** Raspberry Pi + Node-RED Energy Monitor

**Core points:**
- Standalone IoT-style dashboard hosted in Node-RED.
- Uses NESO Carbon Intensity API as the live data source.
- Monitors current carbon intensity, generation mix, and 24h forecast.
- Converts grid data into low-carbon energy decisions.

**Recommended evidence screenshot placeholder:** `[Insert screenshot: dashboard landing page or architecture overview]`

**Speaker notes:** Introduce the project as a low-carbon energy monitoring system. Emphasize that it demonstrates an IoT pipeline through a public cloud data source, even without extra physical sensors.

**Suggested speaking time:** 20 seconds

## Slide 2

**Slide title:** Architecture and Communication

**Core points:**
- Raspberry Pi hosts the Node-RED runtime and Dashboard 2.0.
- Flow sends HTTPS REST GET requests to `/intensity`, `/generation`, and `/intensity/{from}/fw24h`.
- Refresh runs every 10 minutes, with manual refresh available.
- System records HTTP status, latency, record count, and last update time.
- Alerts appear when API data is missing or unavailable.

**Recommended evidence screenshot placeholder:** `[Insert screenshot: architecture panel or communication status table]`

**Speaker notes:** Walk through one refresh cycle from Raspberry Pi to NESO API, then back through Node-RED processing and into the dashboard. Point out that communication evidence is displayed, not hidden.

**Suggested speaking time:** 25 seconds

## Slide 3

**Slide title:** Data Repurposing Logic

**Core points:**
- Classifies carbon-risk level from current gCO2/kWh.
- Calculates a low-carbon index from 0 to 100.
- Derives renewable share and total low-carbon supply.
- Finds the best flexible-load window in the next 24 hours.
- Estimates CO2 saving per shifted kWh and recommends run, delay, or monitor.

**Recommended evidence screenshot placeholder:** `[Insert screenshot: processing logic panel, debug output, or decision support data]`

**Speaker notes:** Present this slide as the main coursework contribution. The system does not only display raw API values; it transforms them into decision-oriented metrics.

**Suggested speaking time:** 35 seconds

## Slide 4

**Slide title:** Dashboard Monitoring

**Core points:**
- Current Metrics page shows carbon intensity, risk, and low-carbon index.
- Forecast page visualizes the next 24 hours of intensity data.
- Generation Mix page separates renewable, low-carbon, fossil, and other sources.
- Decision Support page highlights the best window and recommendation.
- Evidence page supports testing with raw data and communication details.

**Recommended evidence screenshot placeholder:** `[Insert screenshot: dashboard pages, gauges, forecast chart, or generation mix table]`

**Speaker notes:** Describe the dashboard as a monitoring console. Connect each page to the rubric: system architecture, data communication, processing, visualization, and evidence.

**Suggested speaking time:** 30 seconds

## Slide 5

**Slide title:** AI Coach, Eco Quest, and Chatbot

**Core points:**
- AI Coach calculates anomaly score, shift probability, risk probability, and confidence.
- Fixed-weight neural network runs inside Node-RED Function nodes.
- Eco Quest compares appliance load size with the cleanest forecast window.
- Login-gated chatbot explains current metrics and low-carbon decisions.
- Project fallback keeps chatbot answers usable if the local model is unavailable.

**Recommended evidence screenshot placeholder:** `[Insert screenshot: AI Coach page, Eco Quest planner, or chatbot login/chat panel]`

**Speaker notes:** Explain how the project adds user-facing intelligence without depending on heavy cloud AI. Keep the focus on how AI outputs support the energy decision rather than replacing the dashboard metrics.

**Suggested speaking time:** 30 seconds

## Slide 6

**Slide title:** Results, Tests, and Limits

**Core points:**
- Demonstrates end-to-end IoT monitoring from data source to dashboard.
- Tests should confirm refresh, API status, charts, recommendations, alerts, and debug output.
- Login, chatbot fallback, Eco Quest, and profile/logout should also be checked.
- Limits include public API dependency, network availability, and demo-level authentication.
- Future work could add physical power sensors and production Node-RED authentication.

**Recommended evidence screenshot placeholder:** `[Insert screenshot: evidence checklist, successful refresh, or final dashboard state]`

**Speaker notes:** Close by linking the result back to the project goal: raw grid data becomes actionable energy guidance. Mention limitations honestly and show how the design can be extended.

**Suggested speaking time:** 30 seconds
