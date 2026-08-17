# Project Brief: IoT Monitoring and Data Repurposing System

This project demonstrates a complete IoT monitoring pipeline using an Arduino
UNO R4 WiFi, a DHT22 temperature and humidity sensor, InfluxDB Cloud, and
Grafana. The aim is to move beyond raw sensor readings by turning environmental
data into interpreted status, risk, and monitoring outputs.

The sensor layer collects temperature and relative humidity at regular intervals.
Each reading is validated before use so that missing or invalid sensor values do
not get treated as reliable data. The Arduino adds device context and network
status before sending the record onward.

The data processing layer repurposes raw readings into more useful information.
Typical derived outputs include dew point, humidity status, comfort score,
risk code, condensation risk, rapid temperature rise detection, and a concise
recommendation. This is the main data repurposing contribution: the project does
not only display numbers, it explains what those numbers mean.

The communication layer uses WiFi to upload structured time-series records to
InfluxDB Cloud. Tags can identify the device and location, while fields can store
temperature, humidity, comfort score, risk code, upload status, and other derived
outputs. Reconnect and failure logging are important so that the system can show
whether data is fresh and trustworthy.

Grafana is used as the monitoring and evidence layer. It can show gauges, trend
charts, thresholds, upload status, and alert-oriented panels. These visual outputs
make it easier to check both the raw environmental condition and the processed
decision information.

The expected test evidence should cover the full pipeline: hardware wiring,
Serial Monitor output, processed comfort/risk outputs, InfluxDB received data,
InfluxDB schema or bucket setup, Grafana dashboard panels, WiFi disconnect and
reconnect behavior, and upload success or failure logs.

Current package note: the workspace does not currently include the Arduino `.ino`
file or most of the required screenshots. Those files should be added before final
submission.
