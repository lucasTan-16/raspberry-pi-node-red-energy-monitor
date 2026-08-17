# 项目经历（嵌入式 Linux 工程师方向）

## 简历推荐版

### 基于 Raspberry Pi 与 Node-RED 的低碳能源边缘监控系统

**项目角色：** 独立开发　　**项目时间：** 2026.05—2026.06（请按实际时间调整）

**技术栈：** Raspberry Pi、Embedded Linux、C++17、POSIX/termios/Socket、SQLite、systemd、Linux Platform Driver、Device Tree、U-Boot、ARM64 交叉编译、Node-RED 4.1、JavaScript

- 以 Raspberry Pi/Linux 作为边缘计算节点，完成 Node-RED 运行环境与能源监控流程部署；通过定时任务每 10 分钟并发访问 3 个 NESO REST API，采集实时碳强度、发电构成及未来 24 小时共 49 条预测数据。
- 使用 JavaScript Function 节点完成 JSON 数据校验、清洗和特征计算，将原始数据转换为碳风险等级、低碳指数、可再生能源占比、最佳用电窗口及单位电量减排量，并输出“立即运行/延迟运行/持续观察”的决策建议。
- 面向网络波动与异常数据设计容错链路，设置 15 秒请求超时，并覆盖非 JSON 响应、非 2xx 状态码、字段缺失和非法数值等异常；通过 Catch 节点、状态降级、告警通知和下一周期自动重试提升系统可用性。
- 编写 C++17 串口边缘采集代理，使用 termios 配置串口、POSIX Socket 组装 HTTP/1.1 请求；采用 SQLite WAL 构建 store-and-forward 队列，数据先落库、收到服务端 2xx 确认后删除，实现断网缓存与重连补传。
- 编写 GPIO 脉冲计数 Linux Platform Driver，通过 Device Tree Overlay 绑定 GPIO17，提供 `/dev/energy-pulse`、`poll`、`ioctl` 和 sysfs 接口；补充 ARM64 内核模块/应用交叉编译规则及 U-Boot 内核、DTB、overlay 启动脚本。
- 使用 systemd 管理 Node-RED 与采集代理，增加 `/energy-monitor/healthz` 健康端点；guardian 通过 `sd_notify` 定时喂看门狗，连续健康检查失败时触发服务重启，并通过 Node-RED `localfilesystem` context 保存最近采集记录。
- 开发 9 页面响应式监控界面，展示实时仪表、24 小时趋势、通信状态、接口延迟、原始数据及告警信息；实现 `/energy-monitor/auth`、`/energy-monitor/chat` 两个 HTTP 服务端点及 12 小时会话管理。
- 在树莓派端实现无外部依赖的异常评分算法和 8-5-4 固定权重前馈网络推理，输出负载转移概率、碳风险概率及置信度；接入本地 Ollama/Gemma 模型，并在模型不可用时自动切换为规则化回答，保证离线演示能力。

## 一页简历精简版

### 基于 Raspberry Pi 与 Node-RED 的低碳能源边缘监控系统

**技术栈：** Raspberry Pi、Embedded Linux、C++17、POSIX Socket/termios、SQLite、systemd、Linux 驱动、Device Tree、ARM64 交叉编译、Node-RED

- 基于 Raspberry Pi/Linux 部署 Node-RED 边缘监控服务，每 10 分钟并发采集 3 路 REST API 数据，处理实时碳强度、发电构成和未来 24 小时 49 条预测记录。
- 编写 JavaScript 数据处理逻辑，实现字段校验、风险分级、低碳指数、最佳用电窗口及减排量计算，并通过 9 页面 Dashboard 输出实时状态、趋势、决策建议和告警。
- 建立请求超时、HTTP/JSON 校验、异常捕获、状态降级及周期重试机制；实现鉴权与聊天 HTTP 接口，并完成树莓派端轻量级异常检测和本地 AI 推理集成。
- 扩展 C++ 串口/Socket 采集代理与 SQLite 断网队列，使用 systemd 健康看门狗监管服务；实现 GPIO 脉冲字符驱动、Device Tree Overlay、ARM64 交叉编译及 U-Boot 启动集成。

## 面试表述（约 60 秒）

这个项目是一套运行在 Raspberry Pi Linux 上的边缘能源监控系统。我使用 Node-RED 搭建数据采集和处理链路，每 10 分钟并发请求 3 个公开 REST API，并使用 JavaScript 完成数据校验、风险分级和最佳负载窗口计算。为了扩展为完整 Linux 工程，我另外编写了 C++ 串口采集代理：数据先进入 SQLite WAL 队列，再通过 POSIX Socket 上报，只有收到 2xx 才删除，从而支持断网补传。服务由 systemd 管理，guardian 根据健康端点喂看门狗。同时实现了 Device Tree 绑定的 GPIO 脉冲字符驱动、ARM64 交叉编译规则和 U-Boot 启动脚本。项目覆盖 Linux 应用层、串口与网络编程、数据库持久化、服务可靠性以及基础驱动开发。

## 面试追问准备

1. **为什么选择 Node-RED？** 便于快速构建边缘数据流和观察节点状态，同时关键的数据校验、算法与接口逻辑均由 JavaScript Function 节点实现，而不是仅依赖拖拽配置。
2. **系统如何处理断网？** 公共 API 请求失败时进入 Catch 链路并降级界面；串口采集数据则先以事务写入 SQLite WAL，发送失败只增加失败次数并保留原记录，连接恢复后按主键顺序重发，Node-RED 返回 2xx 后才确认删除。
3. **如何判断数据可信？** 同时校验 HTTP 状态、JSON 解析结果、关键字段、数值类型、记录数和更新时间，并在界面展示接口状态与延迟。
4. **“嵌入式”体现在哪里？** 应用层包含树莓派部署、串口、Socket、SQLite 离线队列和 systemd 服务监管；内核层包含 GPIO IRQ、字符设备、poll/ioctl、Device Tree 匹配，并具备 ARM64 交叉编译及 U-Boot 加载 overlay 的启动链路。
5. **后续可以怎样改进（以下尚未实现）？** 在真实电表上完成长时间脉冲与断电恢复测试，为本地 HTTP 上报增加 Unix Domain Socket 或双向认证，增加 OTA A/B 分区回滚，并把 U-Boot 环境中的根分区切换为可回滚的 PARTUUID 方案。

## 使用提醒

- 仓库现已包含 Linux 内核模块、Device Tree Overlay、U-Boot 启动脚本和 ARM64 交叉编译规则，可表述为“GPIO 驱动开发与 U-Boot 启动集成”；未修改 Linux/U-Boot 主线源码，也未做内核裁剪，不能扩大表述。
- systemd、健康看门狗、SQLite 断网队列和 Node-RED 文件上下文已完成代码实现及应用层接口测试；在简历中写成“树莓派部署成果”前，仍应补做目标板编译、服务重启、真实断网、断电恢复和 GPIO 硬件测试。
- 投递偏 C/C++ 岗位时，可将 C++ 串口/Socket/SQLite 采集代理与 GPIO 驱动作为独立子项目重点描述；投递应用层岗位时则保留 Node-RED 数据处理与可靠性链路。
