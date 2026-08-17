# Code Folder

## Included

- `node-red/flows.json` - current Node-RED flow export found in the workspace.
- `node-red/backups/` - historical Node-RED flow exports.
- `node-red/capture_dashboard_screenshots.py` - helper script for dashboard screenshots.
- `node-red/README_node_red_energy_monitor.md` - original project README for the available Node-RED energy monitor.

## Missing For Arduino Submission

The requested Arduino/InfluxDB/Grafana code was not found in the workspace:

- Arduino main `.ino` file.
- InfluxDB Cloud upload code.
- WiFi connect and reconnect logic.
- Data repurposing logic that calculates `comfort_score`, `risk_code`, and related outputs.

Add those files here, preferably under:

```text
code/
└── arduino/
    └── IoT_Monitoring_System.ino
```
