# Raspberry Pi + Node-RED Energy Monitor

This project implements a standalone IoT-style energy monitoring dashboard for Node-RED.
It uses the public NESO Carbon Intensity API, so it can run on a Raspberry Pi without
extra sensors or API keys.

## Linux 工程扩展

- **C++ 应用层：** `native/edge-agent` 使用 termios 读取串口，以 POSIX Socket 发送 HTTP 请求；每条数据先写入 SQLite WAL 队列，收到 Node-RED 2xx 确认后才删除，实现断网缓存与数据库持久化。
- **服务可靠性：** `deploy/systemd` 提供 Node-RED 和采集代理服务；guardian 持续检查 `/energy-monitor/healthz`，通过 `sd_notify` 喂 systemd 看门狗，连续失败时触发受监管重启。
- **Linux 驱动：** `kernel/energy-pulse` 是设备树绑定的 GPIO 脉冲计数平台驱动，提供字符设备、`poll`、`ioctl` 与 sysfs 接口，并包含内核模块和 DT overlay 的 ARM64 交叉编译规则。
- **Bootloader：** `bootloader/u-boot` 包含 U-Boot `boot.cmd`，负责加载 ARM64 内核、DTB、initramfs 和驱动覆盖层；这属于 U-Boot 集成，不等同于修改 U-Boot 源码或 Linux 内核裁剪。
- **部署：** `scripts/install-linux-stack.sh` 创建专用低权限用户、生成采集密钥、安装依赖与 systemd unit，并支持无硬件仿真模式。

Node-RED 接收、鉴权与文件上下文持久化已经完成本机集成测试。C++ 二进制、内核模块、GPIO 电气接口和 U-Boot 启动链仍需在目标 Raspberry Pi/对应 ARM64 sysroot 上完成编译及硬件验证，简历中应按实际验证进度表述。

更完整的简历版本和面试表述见 [`嵌入式Linux工程师_项目经历.md`](./嵌入式Linux工程师_项目经历.md)。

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
- Login-gated AI chatbot for explaining dashboard data and low-carbon decisions

## Rubric Alignment

| Criterion | Evidence in the project |
| --- | --- |
| IoT System Design and Architecture | The dashboard includes an architecture panel showing Raspberry Pi, Node-RED, NESO cloud API, HTTPS REST communication, processing function nodes, Dashboard 2.0, login-gated AI chatbot, and the low-carbon flexible-load monitoring purpose. |
| Data Source and Communication | The flow calls three reliable public API endpoints and displays protocol, endpoint, HTTP status, latency, record count, refresh interval, and last update time. |
| Data Repurposing and Processing Logic | Raw carbon-intensity and generation data are transformed into risk level, low-carbon index, renewable share, low-carbon supply, best load window, CO2 saving per shifted kWh, AI recommendation, chatbot explanations, and alert state. |
| Dashboard and Monitoring Function | The dashboard shows raw data snapshot, processed metrics, AI Coach, trend chart, generation mix, communication status, decision support, chatbot interaction, and high-risk/unavailable-data notifications. |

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

## AI Chatbot and Login

The dashboard includes a responsive `Eco Quest AI` chatbot with a cute floating AI
avatar entry point on desktop and mobile.

- Default language: English.
- Demo username: `student`
- Demo password: `IoT2026!`
- The dashboard gate stores the session in browser `sessionStorage`.
- Browser UI calls Node-RED HTTP endpoints `/energy-monitor/auth` and
  `/energy-monitor/chat`.
- Main model endpoint: local Ollama-compatible API at `http://127.0.0.1:11434/api/chat`
- Main model name: `gemma3:1b`

The chatbot receives the current energy metrics, AI Coach outputs, and Eco Quest
settings from Node-RED flow context. It can answer questions such as whether to
charge now, what the current risk level means, how the AI Coach reached a result,
and when the best low-carbon window occurs.

If Ollama or `gemma3:1b` is not available on the Raspberry Pi, the chatbot returns
an English project-aware fallback answer based on the latest dashboard data, so the
demo remains usable.
The deployed flow uses this fallback immediately unless `flow.ollamaChatEnabled`
is explicitly set to `true`.

The login gate is designed for coursework demonstration. For production access
control, configure Node-RED runtime authentication such as `adminAuth` or
`httpNodeAuth` in `settings.js`.

## Dashboard Pages

The dashboard is split into separate pages so each monitoring module is easier to
read and present:

- `Architecture` at `/dashboard/energy`
- `Current Metrics` at `/dashboard/current`
- `Decision Support` at `/dashboard/decision`
- `AI Coach` at `/dashboard/ai-coach`
- `Eco Quest` at `/dashboard/eco-quest`
- `Forecast` at `/dashboard/forecast`
- `Generation Mix` at `/dashboard/generation`
- `Evidence` at `/dashboard/evidence`
- `Profile` at `/dashboard/profile`

Dashboard navigation uses a temporary left sidebar. Click the menu button in the
top-left header to open the hidden module list.

The `Profile` page stores editable user information in the browser and contains
the dashboard Logout control.

## Visual Style

Each page uses a fresh technological visual layer: a subtle grid background,
glass-style module panels, module-specific accent colors, cleaner gauges, sharper
tables, and responsive spacing for desktop and mobile views. The goal is to make
the system feel like a modern monitoring console while keeping every data module
easy to scan during a live demonstration.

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
- For the Linux runtime stack: Node.js, npm, a C++17 compiler, SQLite development
  headers, OpenSSL and systemd
- For the kernel/boot path: matching Raspberry Pi kernel headers or source tree,
  Device Tree Compiler, U-Boot tools and an AArch64 cross toolchain
- Dashboard 2.0 package:

```sh
npm install @flowfuse/node-red-dashboard
```

You can also install it from Node-RED's Palette Manager by searching for
`@flowfuse/node-red-dashboard`.

## Run

For a Raspberry Pi installation with simulated serial input:

```sh
sudo apt install nodejs npm build-essential libsqlite3-dev openssl
sudo sh scripts/install-linux-stack.sh --simulate
curl http://127.0.0.1:1880/energy-monitor/healthz
journalctl -u energy-monitor -u energy-edge-agent -f
```

For real serial input, edit `/etc/energy-monitor/edge-agent.env`, set
`ENERGY_SIMULATE=0`, select the correct `/dev/tty*` device and restart
`energy-edge-agent.service`.

For a manual Node-RED-only run:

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
- Confirm the login gate rejects wrong credentials and accepts `student` /
  `IoT2026!`.
- Click the floating `Eco AI` avatar on desktop and mobile, ask `Should I charge
  now?`, and confirm the chatbot returns an English answer using current dashboard
  values or the project fallback.
- Change the Eco Quest appliance and kWh slider, then click `Claim challenge`.
  Confirm the CO2 saving, AI difficulty, quest points, and notification update.
- Temporarily break one API URL to confirm the unavailable-data notification appears.
- POST a valid serial-agent sample to `/energy-monitor/ingest`, confirm a `202`
  response, restart Node-RED, and confirm `/energy-monitor/healthz` retains the
  accepted count and latest sample timestamp.
- Disconnect Node-RED while the C++ agent is running, verify rows remain in
  `edge-cache.db`, reconnect it, and confirm the queue drains only after 2xx responses.
- On Raspberry Pi hardware, verify the driver with `read-energy-pulse`, then test
  the U-Boot script over a serial console before relying on unattended boot.

## Data Source

- NESO Carbon Intensity API base URL: `https://api.carbonintensity.org.uk`
- Current intensity endpoint: `/intensity`
- Generation mix endpoint: `/generation`
- 24h forecast endpoint: `/intensity/{from}/fw24h`
