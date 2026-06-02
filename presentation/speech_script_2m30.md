This project presents an IoT Monitoring and Data Repurposing System using Arduino UNO R4 WiFi. Its goal is to turn temperature and humidity readings into operational decisions, not just raw numbers. It targets small storage rooms, cold-chain boxes, or lab spaces where environmental changes can affect safety, quality, and energy use.

The problem is that many low-cost monitoring systems collect data but stop at display. A user may see the latest value, but not whether the condition is safe, whether the data is fresh, or what action should be taken. This project closes that gap by connecting sensing, cloud storage, and dashboard monitoring into one workflow.

The hardware layer uses a DHT22 sensor connected to an Arduino UNO R4 WiFi. The Arduino reads temperature and relative humidity at a fixed interval, attaches a timestamp, checks for missing or invalid readings, and sends data through WiFi. The software layer includes Arduino firmware, optional Node-RED transformation, InfluxDB Cloud for time-series storage, and Grafana for visualization.

DHT22 data collection is designed around stable repeated sampling. Each record contains temperature, humidity, device status, and data age. Instead of treating this as raw telemetry only, the system repurposes it into derived outputs: comfort or storage status, condensation risk, rapid temperature-rise warning, overall risk score, and a short recommendation such as continue monitoring, inspect ventilation, or respond immediately.

Reliability is built into the logic. The system rejects invalid sensor values, flags stale data, separates normal, watch, warning, and critical states, and keeps alerts understandable. This keeps the dashboard useful when the sensor is disconnected or the network becomes unstable.

For cloud upload, processed measurements are written to InfluxDB Cloud as structured time-series points, with device and location tags plus fields such as temperature, humidity, risk score, and alert state. Grafana queries InfluxDB to show live gauges, historical trends, thresholds, and alert panels.

Testing evidence should include Arduino serial output, successful WiFi connection, valid DHT22 readings, InfluxDB records, Grafana panels, and tests with normal, high-temperature, high-humidity, and invalid-data cases.

The main limitations are sensor accuracy, WiFi dependency, and limited environmental variables. However, the project demonstrates a complete IoT pipeline: collect data, repurpose it into decisions, upload it to the cloud, and monitor it clearly in Grafana.
