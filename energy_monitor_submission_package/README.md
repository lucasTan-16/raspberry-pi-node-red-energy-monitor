# Raspberry Pi + Node-RED Energy Monitor Submission Package

This is the clean evidence and code support package for the ECE5702 individual assignment energy monitor project.

Use `energy_monitor_submission.zip` for the evidence/code package. Pair it with the finalized slides and formal report when submitting the full assignment. Earlier draft packages in the workspace are not part of this clean submission set.

## Project Summary

- Use case: low-carbon smart energy monitoring for flexible loads such as EV charging, washing, pumping, or batch processing.
- Runtime: Raspberry Pi hosting Node-RED and Dashboard 2.0 at `http://192.168.100.73:1880`.
- Data source: NESO Carbon Intensity public API.
- Communication: HTTPS REST GET requests to current intensity, generation mix, and 24 hour forecast feeds.
- Data repurposing: raw grid data is converted into carbon risk, low-carbon index, renewable and low-carbon share, best flexible-load window, CO2 saving estimate, recommendation, alert state, AI Coach outputs, and Eco Quest feedback.
- Dashboard: pages for architecture, current metrics, decision support, forecast, generation mix, evidence, AI Coach, Eco Quest, chatbot, and profile/logout.

## Package Contents

- `code/node-red/` contains the Node-RED flow, package manifest, settings, and root project README.
- `slides/` contains the presentation slide deck for the energy monitor project.
- `evidence/` contains fresh Raspberry Pi and dashboard screenshots.
- `rubric/` contains the assignment requirement PDF used for checking the package against the rubric.

## File Count Control

This package is intentionally compressed into a single zip file for submission. The internal file count is kept below 20 so the final report can still be added later if required by the submission portal.

## Fresh Capture Verification

Evidence was captured from the Raspberry Pi service at `http://192.168.100.73:1880`.

- Dashboard page verified: `http://192.168.100.73:1880/dashboard/energy`
- Manual refresh trigger: `POST /inject/inject_refresh`
- Last dashboard update captured: `2026-06-06T15:30:07.080Z`
- Current intensity API: HTTP `200`, `913 ms`, `1` record
- Generation mix API: HTTP `200`, `826 ms`, `1` record
- 24 hour forecast API: HTTP `200`, `913 ms`, `49` records
- Chatbot evidence: login-gated Eco Quest AI opened and answered using the project fallback when the local model was unavailable.

## Demo Access

- Dashboard start page: `http://192.168.100.73:1880/dashboard/energy`
- Demo username: `student`
- Demo password: `IoT2026!`

## Evidence Checklist

| File | Rubric evidence supported |
| --- | --- |
| `evidence/01_node_red_editor_pi_flow.png` | Raspberry Pi Node-RED editor opened on the Energy Monitor flow. |
| `evidence/02_dashboard_architecture_communication.png` | Raspberry Pi role, NESO API source, HTTPS REST communication, HTTP status, latency, record counts, and fresh update time. |
| `evidence/03_current_metrics.png` | Current carbon intensity, low-carbon index, and risk level. |
| `evidence/04_decision_support.png` | Best flexible-load window, CO2 saving per shifted kWh, and run/delay recommendation. |
| `evidence/05_forecast_chart.png` | 24 hour carbon intensity forecast page. |
| `evidence/06_generation_mix.png` | Electricity generation mix with renewable, low-carbon, fossil, and other categories. |
| `evidence/07_evidence_raw_and_processing.png` | Raw data snapshot, API record counts, top generation source, and repurposing logic table. |
| `evidence/08_ai_coach.png` | ML anomaly score, shift probability, classification, confidence, and model card. |
| `evidence/09_eco_quest.png` | Appliance load planner, estimated emissions, saving, points, and AI difficulty. |
| `evidence/10_login_chatbot.png` | Login-gated Eco Quest AI panel answering a charge-now question with live dashboard values. |

## Rubric Coverage Summary

- IoT System Design and Architecture: `01`, `02`
- Data Source and Communication: `02`, `07`
- Data Repurposing and Processing Logic: `04`, `07`, `08`, `09`
- Dashboard and Monitoring Function: `03`, `04`, `05`, `06`, `07`, `08`, `09`, `10`
- Report and Presentation: this package provides supporting screenshots, code, rubric, and slides for those deliverables.

## Submission Note

This package includes the current presentation slide deck. The formal report should be finalized separately using this package's screenshots and evidence.
