This project presents an IoT Monitoring and Data Repurposing System using Arduino UNO R4 WiFi. The goal is simple: collect temperature and humidity, turn them into useful condition information, and make the result visible in the cloud.

The problem is that many low-cost IoT monitors stop at raw sensor values. A number on a screen does not tell the user if the data is fresh, if the storage condition is safe, or what action to take. This system adds that missing decision layer.

At the hardware level, a DHT22 sensor is connected to the Arduino UNO R4 WiFi. The sensor measures temperature and relative humidity at a fixed interval. The Arduino validates each reading, adds device context and time information, and sends the record over WiFi. The software workflow then prepares structured data for InfluxDB Cloud, and Grafana reads that data for monitoring.

The DHT22 collection is designed to be repeatable, not just occasional. Each reading contains temperature, humidity, sensor status, and data age. From these values, the system repurposes raw data into derived outputs. It calculates storage status, humidity status, dew point, condensation risk, rapid temperature rise, an overall risk score, and a clear recommendation.

Reliability is a core part of the design. Invalid or missing sensor values are rejected. Stale data is flagged. The logic separates normal, watch, warning, and critical conditions. If the sensor disconnects or the network becomes unstable, the dashboard should show an understandable fault state instead of pretending the data is healthy.

For cloud monitoring, valid measurements are uploaded to InfluxDB Cloud as time-series points. Tags identify the device and location. Fields store the measured values and processed outputs, such as risk score, alert state, and recommendation. Grafana then displays live gauges, historical trends, thresholds, and alert panels.

Testing evidence focuses on the full pipeline. It includes serial output from the Arduino, WiFi connection status, DHT22 readings, InfluxDB records, Grafana dashboard updates, and test cases for normal, high-temperature, high-humidity, and invalid-data situations.

The main limitations are DHT22 accuracy, WiFi dependency, and the use of only two environmental variables. Even with those limits, the project demonstrates a complete IoT workflow: sense the environment, repurpose data into decisions, upload it to the cloud, and monitor it clearly.
