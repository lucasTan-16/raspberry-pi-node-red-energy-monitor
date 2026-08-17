# Presentation Package

This folder is a coursework delivery package for the IoT Monitoring and Data
Repurposing System presentation.

## Included

- `project_brief.md` - concise project summary for the Arduino/DHT22/InfluxDB/Grafana presentation.
- `slides_outline.md` - 6-slide outline with suggested speaker notes.
- `speech_script_2m30.md` - 2 minute 30 second speaking script.
- `directory_tree.txt` - generated project file structure.
- `pptx/` - generated PowerPoint files.
- `code/node-red/` - available Node-RED project flow files and screenshot helper script.
- `evidence/` - available screenshot evidence.
- `rubric/` - placeholder folder for the assignment rubric or marking criteria.

## Important Status Note

The current workspace contains two different project narratives:

- The available root `README.md` and `flows.json` describe a Raspberry Pi + Node-RED
  energy monitor using the NESO Carbon Intensity API.
- The presentation outline and speech script describe an Arduino UNO R4 WiFi +
  DHT22 environmental monitor that uploads to InfluxDB Cloud and is visualized in
  Grafana.

This package follows the Arduino/InfluxDB/Grafana presentation brief because that
matches the requested checklist. However, the Arduino `.ino` firmware, InfluxDB
upload code, WiFi reconnect code, and most evidence screenshots were not found in
the workspace. See `PACKAGE_STATUS.md` and `evidence/EVIDENCE_CHECKLIST.md`.

## PPT Settings

- Speaking duration: 2 minutes 30 seconds.
- Slide count: 6 slides.
- Language: English.
- Speaker notes: included in `slides_outline.md`.
- PowerPoint files: included in `pptx/`.
- School template: not found in the workspace.

## Suggested Submission Flow

1. Open `pptx/IoT_Monitoring_2m30_Presentation_with_screenshots.pptx`.
2. Replace placeholder evidence with final screenshots.
3. Add the assignment rubric PDF or screenshot to `rubric/`.
4. Add Arduino firmware and InfluxDB upload code to `code/arduino/`.
5. Re-zip the package after the missing files are added.
