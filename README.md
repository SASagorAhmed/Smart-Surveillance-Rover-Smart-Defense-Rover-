# Smart Surveillance Rover / Smart Defense Rover

> AI-powered hazard detection and surveillance system for defense, rescue, and industrial safety — integrating metal detection, toxic gas monitoring, obstacle avoidance, live video streaming, and wireless control.

An advanced intelligent rover designed for hazardous environment monitoring. The system combines landmine (metal) detection, toxic gas sensing, AI-based object recognition, and a secure automated target response mechanism. Built on a dual-controller architecture, it supports both **manual** and **autonomous** operation with real-time surveillance via ESP32-CAM and IoT connectivity for remote monitoring, alerts, and data logging.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Objectives](#objectives)
- [System Architecture](#system-architecture)
- [Major Features](#major-features)
- [Safety Logic](#safety-logic)
- [Hardware Components](#hardware-components)
- [Repository Structure](#repository-structure)
- [Hardware Diagrams](#hardware-diagrams)
- [Firmware Modules](#firmware-modules)
- [Communication Protocols](#communication-protocols)
- [Getting Started](#getting-started)
- [Outcome](#outcome)
- [License](#license)

---

## Project Overview

This project proposes an advanced intelligent rover system designed for hazardous environment monitoring, integrating landmine (metal) detection, toxic gas sensing, AI-based object recognition, and a secure automated target response mechanism.

The system is built using a **dual-controller architecture** where **Arduino Uno** handles sensor processing and motor control, while **ESP32-CAM** manages WiFi communication and live video streaming — ensuring compliance with multi-microcontroller requirements.

The rover operates in both manual and autonomous modes, providing flexibility in dangerous environments. Real-time surveillance is enabled using ESP32-CAM, while IoT connectivity allows remote monitoring, alert notifications, and data logging through a web/mobile interface. A safe balloon-based target system simulates defense operations with strict safety logic.

The system uses multiple communication protocols (**I2C**, **UART**, **WiFi**, optional **SPI**), making it robust, scalable, cost-effective, and suitable for real-world applications in defense, rescue, and industrial safety.

---

## Objectives

- Design a smart, safe, and intelligent rover capable of detecting hidden threats (metal/mines) and monitoring environmental hazards (gas).
- Perform controlled target response actions using automated logic with a safety-first approach.
- Demonstrate real-world applications of embedded systems, IoT, AI, and multi-protocol communication.
- Deliver a professional, exhibition-ready system with strong real-world applicability.

---

## System Architecture

```mermaid
flowchart TB
  subgraph remote [TX Remote - Arduino Uno]
    OLED[OLED Display I2C]
    Buttons[Direction and Mode Buttons]
    NRF_TX[nRF24 Transmitter]
  end

  subgraph rover [RX Rover - Arduino Uno]
    Sensors[Metal MQ2 Ultrasonic]
    Motors[L298N DC Motors]
    Servos[Servo Trigger System]
    NRF_RX[nRF24 Receiver]
    Alerts[Buzzer LED Safety Logic]
  end

  subgraph streaming [ESP32-CAM Module]
    Cam[Live Camera]
    WiFi[WiFi HTTP Server]
  end

  subgraph client [Operator]
    Web[Web or Mobile Dashboard]
  end

  Buttons --> NRF_TX
  NRF_TX -->|SPI nRF24| NRF_RX
  NRF_RX --> Motors
  Sensors --> Alerts
  Sensors --> NRF_RX
  Cam --> WiFi
  WiFi --> Web
```

### Block Diagram

![System Block Diagram](./block%20diagram.png)

---

## Major Features

### 1. Advanced Landmine Detection System (Metal Detection)

The rover continuously scans the ground using a metal detector sensor. When metal is detected, the rover immediately stops, activates buzzer and LED alerts, and displays warning messages on the OLED display and web interface. This simulates real-world landmine detection.

### 2. Smart Gas Detection and Safety Control

The MQ-2 gas sensor monitors environmental gas levels continuously. If the gas level exceeds a threshold, the system triggers alerts, disables the target response system, and restricts unsafe operations to ensure safety.

### 3. Dual Mode Rover Control System

| Mode | Description |
|------|-------------|
| **Manual Mode** | User controls the rover via the remote transmitter with OLED feedback; ESP32-CAM provides live video streaming over WiFi. |
| **Autonomous Mode** | The rover navigates automatically using ultrasonic sensors and obstacle avoidance logic. |

### 4. Real-Time Live Surveillance System

ESP32-CAM provides continuous live video streaming over WiFi, enabling remote monitoring for navigation, hazard detection, and surveillance.

### 5. AI-Based Object Target Detection System

The system uses camera-based object detection (mobile/edge AI) to identify targets (balloons). If a target is within range and conditions are safe, the servo motor activates a safe trigger mechanism.

### 6. Smart Safety Integration System

A centralized decision system ensures coordinated, safe operation across all subsystems (see [Safety Logic](#safety-logic)).

### 7. Multi-Level Alert and Notification System

LEDs, buzzer, OLED display, and IoT dashboard provide alerts for:

- Metal detection
- Gas leakage
- Target detection

### 8. IoT-Based Monitoring and Data Logging

Sensor data and rover status are transmitted via WiFi to a web/mobile dashboard for real-time monitoring and analysis.

### 9. Expandable GPS Tracking System (Optional)

A GPS module can be added to track and store hazard locations for mapping dangerous zones.

---

## Safety Logic

| Condition | System Response |
|-----------|-----------------|
| **Metal detected** | Rover stops immediately; buzzer and LED alerts activate; OLED and remote display warnings; only backward movement allowed until clear. |
| **Gas detected** | Alerts triggered; target response system disabled; unsafe operations restricted. |
| **Target detected** | Servo trigger action allowed only when metal and gas conditions are safe. |
| **Obstacle detected (autonomous)** | Rover stops or changes direction based on ultrasonic distance reading. |

---

## Hardware Components

| Category | Components |
|----------|------------|
| **Controllers** | Arduino Uno (sensor processing), ESP32-CAM (WiFi streaming) |
| **Sensors** | Metal detector module, MQ-2 gas sensor, HC-SR04 ultrasonic sensor |
| **Actuators** | L298N motor driver, DC motors with rover chassis, servo motors (trigger mechanism) |
| **Indicators** | Buzzer, LED indicators, OLED display (I2C) |
| **Safety** | Relay module (safety cutoff system) |
| **Power** | Rechargeable battery pack |
| **Communication** | nRF24L01 wireless module (TX/RX), WiFi (ESP32-CAM) |
| **Optional** | GPS module, SD card module (SPI data logging) |

---

## Repository Structure

```
Smart-Surveillance-Rover/
├── README.md
├── LICENSE
├── block diagram.png
├── RX_Car_nrf_bb.jpg.jpeg
├── TX_Remote-_bb.jpg.jpeg
├── .githooks/
│   └── commit-msg                   # Strips AI attribution from commit messages
├── ESP32_CAM_Robot/
│   └── ESP32_CAM_Robot/
│       └── ESP32_CAM_Robot.ino      # WiFi live video stream (ESP32-CAM)
├── RX_car_new_code/
│   └── RX_car_new_code.ino          # Rover: sensors, motors, servos, nRF RX
└── TX_remote_new_code/
    └── TX_remote_new_code.ino       # Remote: OLED UI, buttons, nRF TX
```

| Path | Description |
|------|-------------|
| `TX_remote_new_code/` | Handheld remote controller firmware — direction buttons, auto mode, OLED status display, nRF24 transmitter. |
| `RX_car_new_code/` | Onboard rover firmware — metal/gas/ultrasonic sensing, motor control, servo trigger, autonomous navigation, nRF24 receiver. |
| `ESP32_CAM_Robot/` | ESP32-CAM firmware — WiFi setup and HTTP live video streaming. |
| `block diagram.png` | Full system block diagram. |
| `RX_Car_nrf_bb.jpg.jpeg` | Breadboard wiring diagram for the rover receiver unit. |
| `TX_Remote-_bb.jpg.jpeg` | Breadboard wiring diagram for the remote transmitter unit. |

---

## Hardware Diagrams

### System Block Diagram

![System Block Diagram](./block%20diagram.png)

*Overall system architecture showing controllers, sensors, communication links, and subsystems.*

### Rover Receiver — Breadboard Layout

![Rover Receiver Breadboard](./RX_Car_nrf_bb.jpg.jpeg)

*Arduino Uno receiver unit on the rover — sensors, motor driver, servos, and nRF24 module.*

### Remote Transmitter — Breadboard Layout

![Remote Transmitter Breadboard](./TX_Remote-_bb.jpg.jpeg)

*Handheld remote controller — OLED display, control buttons, buzzer, and nRF24 module.*

---

## Firmware Modules

| Folder | Controller | Role | Key Libraries |
|--------|------------|------|---------------|
| `TX_remote_new_code/` | Arduino Uno | Manual remote control, OLED status, metal/gas alert display | nRF24, Adafruit SSD1306 |
| `RX_car_new_code/` | Arduino Uno | Sensor fusion, motor drive, autonomous mode, servo trigger | nRF24, Servo, HC-SR04 |
| `ESP32_CAM_Robot/` | ESP32-CAM | Live HTTP/MJPEG video streaming over WiFi | esp_camera, WiFi, HTTP server |

---

## Communication Protocols

| Protocol | Usage |
|----------|-------|
| **I2C** | OLED display on the remote transmitter (SSD1306) |
| **SPI** | nRF24L01 wireless communication between TX remote and RX rover |
| **UART** | Serial debugging and optional command interface on rover |
| **WiFi** | ESP32-CAM live video stream to web/mobile client |
| **SPI (optional)** | SD card module for data logging |

---

## Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) (or PlatformIO)
- Arduino Uno boards (×2) — one for remote, one for rover
- ESP32-CAM module with USB programmer
- Required libraries: `RF24`, `Adafruit SSD1306`, `Adafruit GFX`, `Servo`

### Flash Instructions

1. **Remote (TX)** — Open `TX_remote_new_code/TX_remote_new_code.ino`, select **Arduino Uno**, and upload.
2. **Rover (RX)** — Open `RX_car_new_code/RX_car_new_code.ino`, select **Arduino Uno**, and upload.
3. **Camera (ESP32-CAM)** — Open `ESP32_CAM_Robot/ESP32_CAM_Robot/ESP32_CAM_Robot.ino`, select **AI Thinker ESP32-CAM**, and upload.

### Configuration

> **Security note:** Before deploying or sharing this repository, replace the hardcoded WiFi credentials (`ssid` and `password`) in `ESP32_CAM_Robot/ESP32_CAM_Robot/ESP32_CAM_Robot.ino` with your own network details or use a separate `secrets.h` file excluded from version control.

### Git Hooks (optional)

To enable the commit message policy hook after cloning:

```bash
git config core.hooksPath .githooks
```

---

## Outcome

The final system is a fully functional intelligent rover capable of detecting hazards, monitoring environmental conditions, performing safe target response actions, and providing real-time surveillance. It integrates embedded systems, IoT, AI, and multiple communication protocols (I2C, UART, WiFi, optional SPI) into a robust and cost-effective solution.

The project ensures professional design, efficient control, and strong real-world applicability — making it highly competitive for project exhibitions and capable of achieving top positions.

---

## License

This project is licensed under the [Apache License 2.0](LICENSE).
