# Speech Script: Raspberry Pi and Node-RED Energy Monitor

This project is a Raspberry Pi and Node-RED energy monitoring system that turns public carbon-intensity data into practical low-carbon decisions. Instead of using extra physical sensors, it uses the NESO Carbon Intensity API as the live data source, so it can run without additional hardware or API keys while still showing a complete IoT-style pipeline.

The monitoring problem is that a raw carbon-intensity value does not clearly tell a user what to do. The system therefore repurposes grid data into decision support for flexible electricity loads, such as EV charging, washing, pumping, or batch processing.

The architecture starts with Node-RED running on a Raspberry Pi. The flow sends HTTPS REST GET requests to three feeds: current carbon intensity, electricity generation mix, and a twenty-four-hour forecast. For every refresh, it records endpoint path, HTTP status, latency, record count, and last update time. This makes the communication layer visible and auditable.

The processing layer is the key contribution. Function nodes classify the current carbon-risk level, calculate a low-carbon index from zero to one hundred, derive renewable share and total low-carbon supply, scan the forecast for the best flexible-load window, and estimate the CO2 saving for each shifted kilowatt-hour. The final output is a simple recommendation: run now, delay, or monitor before starting a large load.

The dashboard is built with Node-RED Dashboard 2.0 and is divided into focused pages for architecture, current metrics, decision support, AI Coach, Eco Quest, forecast, generation mix, evidence, and profile. Users can see gauges, trend charts, raw data snapshots, communication status, alerts, and the best low-carbon window in one interface.

The project also adds user-facing intelligence. The AI Coach combines lightweight anomaly scoring with a fixed-weight neural network to produce shift probability, carbon-risk probability, challenge difficulty, and confidence. Eco Quest lets users choose an appliance and load size, then compare running now with the cleanest forecast window. A login-gated chatbot explains dashboard data and uses a project-aware fallback when the local model is unavailable.

Overall, the system demonstrates a complete monitoring workflow: data source, communication, processing, visualization, and decision support. Its main limits are API and network dependency, demo-level authentication, and no local power sensor, but it shows how IoT data can become actionable energy guidance.
