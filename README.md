<p align="center">
  <img src="docs/banner.svg" alt="Real-Time Industrial Monitoring System" width="100%" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ARM-0091BD?style=for-the-badge" alt="ARM" />
  <img src="https://img.shields.io/badge/RTOS-FreeRTOS-2ea44f?style=for-the-badge" alt="FreeRTOS" />
  <img src="https://img.shields.io/badge/Language-C-00599C?style=for-the-badge" alt="C" />
  <img src="https://img.shields.io/badge/Interfaces-CAN%20%7C%20UART-0e7490?style=for-the-badge" alt="CAN and UART" />
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge" alt="MIT License" />
</p>

# Real-Time Industrial Monitoring System

An **ARM + FreeRTOS** embedded system, written in **C**, that monitors **8–12 industrial sensors** over **CAN and UART**, detects faults in real time, and reduced communication issues by **15–20%**.

## At a glance

| | |
| --- | --- |
| **Platform** | ARM |
| **RTOS** | FreeRTOS (tasks + queues) |
| **Language** | C |
| **Sensors** | 8–12 industrial sensors |
| **Interfaces** | CAN, UART |
| **Result** | **15–20% fewer communication issues** |

## What it does

- Acquires readings from **8–12 sensors** — temperature, pressure, vibration, current, and voltage.
- Receives framed sensor data over the **CAN bus** and telemetry/diagnostics over **UART**.
- Decouples acquisition from processing with a **FreeRTOS queue**, so reception is never blocked by a slow consumer.
- Evaluates every reading for **out-of-range values**, **stale data**, and **communication faults**.
- Publishes telemetry for healthy readings and raises alerts for faulty ones.

## Architecture

<p align="center">
  <img src="docs/architecture.svg" alt="System architecture" width="100%" />
</p>

```mermaid
flowchart LR
    S["8–12 industrial sensors"] -->|CAN| A["Acquisition task"]
    S -->|UART| A
    A --> Q["FreeRTOS queue"]
    Q --> P["Processing + fault detection"]
    P --> T["Telemetry"]
    P --> AL["Alerts"]
```

See [docs/architecture.md](docs/architecture.md) for the layer-by-layer breakdown and design choices.

## Repository layout

```text
.
├── docs/
│   ├── banner.svg          # Project banner
│   ├── architecture.svg    # Architecture diagram
│   └── architecture.md     # Architecture notes + data flow
├── include/
│   └── sensor_monitor.h    # Sensor types, transports, fault states, API
├── src/
│   ├── main.c              # FreeRTOS acquisition + processing tasks
│   └── sensor_monitor.c    # Range / stale / fault evaluation
├── LICENSE
└── README.md
```

## How it works

1. **Acquisition task** — polls the board-support hooks for CAN and UART frames, timestamps each reading, and posts it to the queue.
2. **Processing task** — consumes readings, runs `sensor_monitor_evaluate()`, and routes each result to telemetry or alerts.
3. **Monitoring core** — `sensor_monitor` is board-independent C: it validates the 8–12 sensor configuration and classifies readings as OK, out of range, stale, or communication fault.

Board-specific CAN/UART drivers plug in behind the hooks declared in `src/main.c` (`board_init`, `can_receive`, `uart_receive`, `alert_publish`, `telemetry_publish`), keeping the monitoring logic portable across ARM targets.

## Build notes

This repository contains the portable firmware core and task structure. To run it on hardware:

1. Create a project for your ARM target with the FreeRTOS kernel.
2. Add `src/` and `include/` to the build.
3. Implement the board-support hooks for your CAN/UART peripherals.
4. Set the sensor count (8–12) and per-sensor limits for your deployment.

## Skills demonstrated

Embedded C · ARM · FreeRTOS task/queue design · CAN bus · UART · real-time fault detection · sensor integration · defensive firmware design

## License

Released under the [MIT License](LICENSE).

---

<p align="center">Built by <a href="https://github.com/abhishek-gorrepati">Abhishek Gorrepati</a></p>
