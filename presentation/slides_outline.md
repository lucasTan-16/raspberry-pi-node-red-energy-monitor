# PPT Outline: IoT Monitoring and Data Repurposing System

## Slide 1

**Slide title:** IoT Monitoring and Data Repurposing System

**Main message:** The project turns Arduino sensor readings into cloud-based monitoring and decision support.

**Bullet points:**
- Arduino UNO R4 WiFi collects environmental data.
- DHT22 measures temperature and humidity.
- Processed results are stored in InfluxDB Cloud.
- Grafana presents live status, trends, and alerts.

**Evidence screenshot placeholder:** `[Insert screenshot: final Grafana dashboard overview or system title slide]`

**Speaker notes:** Introduce the system goal directly: this is not just a sensor display, but a small IoT pipeline that converts raw readings into meaningful decisions.

**Suggested speaking time:** 20 seconds

## Slide 2

**Slide title:** Problem Statement and System Overview

**Main message:** Raw sensor values are useful, but users need context, risk levels, and recommended actions.

**Bullet points:**
- Low-cost systems often show only the latest value.
- Users may not know whether readings are safe or stale.
- The system connects sensing, processing, storage, and visualization.
- Output includes status, risk score, alert state, and recommendation.

**Evidence screenshot placeholder:** `[Insert screenshot: project overview diagram or Node-RED/serial workflow evidence]`

**Speaker notes:** Explain the gap between collecting data and using data. The project solves this by repurposing DHT22 readings into operational meaning.

**Suggested speaking time:** 25 seconds

## Slide 3

**Slide title:** Hardware and Software Architecture

**Main message:** The architecture separates sensing, processing, cloud storage, and monitoring.

**Bullet points:**
- Hardware: Arduino UNO R4 WiFi plus DHT22 sensor.
- Firmware reads temperature and humidity at fixed intervals.
- WiFi sends readings to the processing or upload layer.
- InfluxDB Cloud stores time-series measurements.
- Grafana queries InfluxDB for dashboard panels.

**Evidence screenshot placeholder:** `[Insert screenshot: Arduino wiring, serial monitor, or architecture diagram]`

**Speaker notes:** Walk through the path of one reading: DHT22 measurement, Arduino validation, WiFi transmission, cloud storage, and dashboard display.

**Suggested speaking time:** 25 seconds

## Slide 4

**Slide title:** Data Repurposing and Reliability Design

**Main message:** The system converts raw temperature and humidity into risk-aware outputs and handles unreliable data.

**Bullet points:**
- Derived metrics include condensation risk and overall risk score.
- Rules classify status as normal, watch, warning, or critical.
- Recommendations translate data into actions.
- Invalid, missing, or stale readings are flagged.
- Alerts remain clear during sensor or network issues.

**Evidence screenshot placeholder:** `[Insert screenshot: processed data output, alert test, or risk logic table]`

**Speaker notes:** Emphasize that repurposing is the key contribution: the system adds interpretation, thresholds, and recommendations instead of only forwarding raw values.

**Suggested speaking time:** 30 seconds

## Slide 5

**Slide title:** InfluxDB Cloud, Grafana, and Testing Evidence

**Main message:** Cloud storage and dashboards make the monitoring result visible, traceable, and testable.

**Bullet points:**
- InfluxDB receives structured points with device tags and measured fields.
- Grafana shows live gauges, historical trends, thresholds, and alert panels.
- Tests cover normal, high-temperature, high-humidity, and invalid-data cases.
- Evidence should show serial output, InfluxDB records, and Grafana updates.

**Evidence screenshot placeholder:** `[Insert screenshot: InfluxDB Data Explorer plus Grafana dashboard panels]`

**Speaker notes:** Use this slide as the main proof slide. Point to the screenshots and connect each one to a tested part of the pipeline.

**Suggested speaking time:** 35 seconds

## Slide 6

**Slide title:** Results, Limitations, and Conclusion

**Main message:** The project demonstrates a complete IoT pipeline from sensing to cloud-based decision monitoring.

**Bullet points:**
- Results show live data collection and dashboard monitoring.
- Repurposed outputs help users understand risk and response.
- Limitations include DHT22 accuracy, WiFi dependency, and limited sensor types.
- Future work could add more sensors, calibration, and automated alerts.
- Conclusion: the system turns simple environmental data into practical decisions.

**Evidence screenshot placeholder:** `[Insert screenshot: final test checklist, successful upload log, or completed dashboard]`

**Speaker notes:** Close by summarizing the value: the system collects data, checks reliability, uploads it to the cloud, and presents decisions clearly in Grafana.

**Suggested speaking time:** 20 seconds
