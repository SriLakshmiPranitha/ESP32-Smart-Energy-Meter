# Project Overview

## 1. Introduction

The ESP32-Based IoT Smart Energy Meter is designed to monitor electrical parameters and estimate energy consumption and electricity costs. It uses an ESP32 microcontroller along with voltage and current sensors to collect and process electrical measurements.

The system provides local monitoring through an LCD and remote monitoring through the Blynk IoT platform.

## 2. Objectives

- Monitor AC voltage and load current.
- Calculate active power.
- Track energy consumption in kilowatt-hours (kWh).
- Estimate electricity costs using a predefined tariff.
- Provide remote monitoring through Wi-Fi.
- Store energy readings in EEPROM.

## 3. Working Principle

The voltage and current sensors collect electrical signals from the monitored supply and load. These signals are processed by the ESP32 using the EmonLib library.

The controller calculates voltage, current and active power. Energy consumption is estimated over time, and the electricity cost is calculated using a predefined tariff.

The measured and calculated values are transmitted to the Blynk IoT dashboard through Wi-Fi. The LCD provides local display of the readings.

## 4. Software Architecture

The software consists of the following functions:

- **Sensor Measurement:** Reads voltage and current using EmonLib.
- **Power Calculation:** Obtains active power from the sensor measurements.
- **Energy Calculation:** Accumulates energy consumption in kWh.
- **Cost Estimation:** Calculates the estimated electricity cost.
- **Data Storage:** Stores accumulated energy readings in EEPROM.
- **IoT Communication:** Sends monitoring values to Blynk using virtual pins V0–V4.
- **LCD Display:** Displays electrical parameters and estimated cost.
- **Reset Function:** Resets stored energy consumption through a push button.

## 5. Applications

- Electricity monitoring in educational institutions.
- Energy awareness in residential buildings.
- Monitoring electricity consumption in small facilities.
- Supporting energy conservation initiatives.

## 6. Project Scope

The current prototype focuses on monitoring electrical parameters, tracking energy consumption and estimating electricity costs for a connected load.

The system provides both local and Wi-Fi-based remote monitoring.

## 7. Expected Benefits

- Better understanding of electricity consumption.
- Easy access to energy monitoring information.
- Improved awareness of unnecessary electricity usage.
- Support for energy conservation practices.
