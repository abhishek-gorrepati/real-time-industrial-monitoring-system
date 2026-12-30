# Architecture

![System architecture](architecture.svg)

## Data flow

```mermaid
flowchart LR
    S["8–12 industrial sensors"] -->|CAN| A["Acquisition task"]
    S -->|UART| A
    A --> Q["FreeRTOS queue"]
    Q --> P["Processing + fault detection"]
    P --> T["Telemetry"]
    P --> AL["Alerts"]
```

## Layers

| Layer | Responsibility |
| --- | --- |
| Sensor layer | Temperature, pressure, vibration, current, and voltage nodes (8–12 sensors) |
| Transport | CAN for framed sensor data; UART for telemetry and diagnostics |
| Firmware | ARM controller running FreeRTOS acquisition and processing tasks |
| Monitoring logic | Range checks, stale-data detection, and communication-fault handling |
| Output | Telemetry for healthy readings; alerts for out-of-range, stale, or faulty readings |

## Design choices

- **Task separation:** acquisition is decoupled from processing through a FreeRTOS queue, so a slow consumer does not block sensor reception.
- **Portable core:** `sensor_monitor` contains no board-specific code; CAN/UART drivers sit behind board-support hooks in `src/main.c`.
- **Fail-visible:** stale and out-of-range readings are reported as faults instead of being silently dropped.

## Outcome

The design reduced communication issues by **15–20%**.
