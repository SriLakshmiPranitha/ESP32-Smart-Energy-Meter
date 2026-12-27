# ESP32-Based IoT Smart Energy Meter

An IoT-based energy monitoring system that measures electrical parameters, tracks energy consumption, and estimates electricity costs in real time using ESP32 and the Blynk platform.

## Overview

The Smart Energy Meter uses voltage and current sensors to monitor electricity consumption. An ESP32 processes the sensor readings, calculates electrical parameters, and sends the data to a Blynk IoT dashboard through Wi-Fi.

The system helps users understand their electricity usage and encourages energy conservation.

## Key Features

- Real-time voltage monitoring
- Current measurement
- Active power calculation
- Energy consumption tracking (kWh)
- Estimated electricity cost calculation
- Wi-Fi-based remote monitoring
- Energy data storage using EEPROM

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Development Board | Main controller and Wi-Fi communication |
| ZMPT101B Voltage Sensor | AC voltage measurement |
| ACS712-30A Current Sensor | Current measurement |
| 16×2 LCD with I²C | Local display |
| Push Button | Reset stored energy |
| Regulated 5V Supply | Power supply |
| Breadboard and Jumper Wires | Circuit connections |
| Bulb | Test load |

## Technologies Used

- Arduino IDE
- Arduino C++
- ESP32
- Blynk IoT Platform
- EmonLib
- EEPROM
- I²C Communication

## System Architecture

1. Voltage and current sensors collect electrical measurements.
2. ESP32 processes the sensor readings.
3. Electrical parameters and energy consumption are calculated.
4. Data is transmitted to the Blynk IoT platform through Wi-Fi.
5. The dashboard displays monitoring values and estimated electricity costs.

## Dashboard Parameters

| Virtual Pin | Parameter |
|---|---|
| V0 | Voltage (V) |
| V1 | Current (A) |
| V2 | Active Power (W) |
| V3 | Energy Consumption (kWh) |
| V4 | Estimated Cost (₹) |

## Project Structure

```text
ESP32-Smart-Energy-Meter/
│
├── README.md
├── src/
│   └── smart_energy_meter.ino
├── hardware/
│   ├── components_list.md
│   └── connections.md
├── docs/
│   ├── project_overview.md
│   └── circuit_diagram.png
├── dashboard/
│   └── dashboard_screenshots/
├── testing/
│   └── test_results/
└── images/
    └── project_photos/
```

## Getting Started

### Requirements

- Arduino IDE
- ESP32 board package
- Required Arduino libraries
- Blynk account and configured device
- ESP32 hardware and sensor modules

### Setup

1. Clone or download this repository.
2. Open the Arduino source file in Arduino IDE.
3. Install the required libraries.
4. Configure your Wi-Fi credentials and Blynk authentication token locally.
5. Connect the hardware according to the circuit documentation.
6. Upload the firmware to the ESP32.
7. Open the Blynk dashboard to monitor the readings.

**Security Note:** Do not publish Wi-Fi passwords, Blynk authentication tokens, or other private credentials in the repository.

## Project Team

- Rathnakaram Naveen Kumar Raju
- Ramu Naga Venkata Sri Lakshmi Pranitha
- Ratakonda Vinay Kumar
- Addepalli Vyshnavi Sri Madhu Malini

## Future Improvements

- Multi-room energy monitoring
- Appliance-level energy tracking
- Automated alerts for unusual consumption
- Relay-based appliance control
- Improved measurement accuracy and calibration

---
**License:** Not specified.
```
