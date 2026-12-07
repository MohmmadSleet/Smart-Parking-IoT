# 🚗 Smart Parking System – IoT

An IoT-based Smart Parking System developed using ESP32, ultrasonic sensors, MQTT, Node-RED, and FlowFuse Dashboard 2.0 for real-time monitoring and automated parking management.

## 📌 Project Overview

This project was developed as part of the Embedded Systems and IoT course at Palestine Technical University – Kadoorie (PTUK).

The system automatically manages parking availability, controls entry and exit gates, and provides real-time monitoring through a web-based dashboard.

## ✨ Features

- Real-time parking space detection.
- Automated entry and exit gates.
- Automatic calculation of available parking spaces.
- LCD display for parking information.
- RGB LED indicators for parking status.
- Buzzer alerts when the parking area is full.
- Wi-Fi connectivity and automatic reconnection.
- MQTT-based communication.
- Real-time dashboard monitoring.
- Entry and exit gate status monitoring.
- Live distance measurements.

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| C++ | Embedded programming |
| Velxio | Hardware simulation |
| Wi-Fi | Network connectivity |
| MQTT | IoT communication |
| EMQX | MQTT Broker |
| Node-RED | Data reception and processing |
| FlowFuse Dashboard 2.0 | Real-time visualization |
| JSON | Data exchange format |

## 🔌 Hardware Components

- 1 × ESP32 DevKit
- 4 × HC-SR04 Ultrasonic Sensors
- 2 × Servo Motors
- 1 × LCD 1602 I2C
- 1 × RGB LED
- 1 × Piezo Buzzer

## ⚙️ System Architecture

**Ultrasonic Sensors → ESP32 → Wi-Fi → MQTT Broker → Node-RED → Dashboard**

The ESP32 collects sensor readings, processes parking availability, controls the gates, and publishes JSON messages to the MQTT broker.

Node-RED subscribes to the MQTT topic and displays the received information through an interactive dashboard.

## 🚦 System Logic

- Entry gate opens when a vehicle is detected and parking spaces are available.
- Exit gate opens when a vehicle is detected.
- Gates automatically close after 2.5 seconds.
- Green LED indicates available parking spaces.
- Red LED indicates that the parking area is full.
- Blue LED indicates a sensor error.
- The buzzer provides an alert when all parking spaces are occupied.

## 📊 Dashboard

The dashboard provides real-time monitoring of:

- Available parking spaces.
- Overall parking status.
- Slot A and Slot B occupancy.
- Entry and exit gate status.
- Entry and exit sensor distances.

## 📡 MQTT Configuration

| Property | Value |
|---|---|
| Broker | broker.emqx.io |
| Port | 1883 |
| Topic | sleet/smartparking/status |
| Protocol | MQTT 3.1.1 |
| QoS | 0 |
| Data Format | JSON |

The public MQTT broker is used for educational and demonstration purposes.

## 📂 Project Files

| File | Description |
|---|---|
| SmartParking.vlx | Complete Velxio simulation project |
| SmartParking_MQTT_Gates.ino | ESP32 source code |
| NodeRED_Flow.json | Node-RED flow and dashboard configuration |
| Demo.mp4 | Project demonstration video |

## 🚀 How to Run

1. Download or clone this repository.
2. Import SmartParking.vlx into Velxio.
3. Install Node-RED.
4. Install the @flowfuse/node-red-dashboard package.
5. Import NodeRED_Flow.json into Node-RED.
6. Deploy the Node-RED flow.
7. Start the ESP32 simulation.
8. Open the dashboard at http://localhost:1880/dashboard.

## 🎥 Project Demonstration

[Watch the project demonstration](./Demo.mp4)

## 🎯 Skills Demonstrated

- Embedded Systems Programming
- Internet of Things (IoT)
- Network Communication
- Sensor Integration
- Automation and Control
- Real-Time Data Visualization
- System Integration
- Problem-Solving and Debugging

## 🔮 Future Improvements

- Mobile application integration.
- Secure MQTT communication.
- Database integration for parking history.
- Online parking reservations.
- Support for larger parking areas.
- Remote gate control.

## 👨‍💻 Developer

**Mohammad Jameel Ahmad Sleet**

Computer Engineering Student

Palestine Technical University – Kadoorie (PTUK)

GitHub: https://github.com/MohmmadSleet

---

Developed as an academic IoT project combining embedded systems, automation, networking, and real-time monitoring.
