# Hardware Connections

This document describes the pin configuration and connections between the ESP32 development board and the components used in the Smart Energy Meter.

## ESP32 Pin Configuration

| S. No. | Component | Component Pin | ESP32 Pin |
|---|---|---|---|
| 1 | ZMPT101B Voltage Sensor | Analog Output (OUT) | GPIO 34 |
| 2 | ACS712 Current Sensor | Analog Output (OUT) | GPIO 35 |
| 3 | LCD with I²C Module | SDA | GPIO 21 |
| 4 | LCD with I²C Module | SCL | GPIO 22 |
| 5 | Push Button | One terminal | GPIO 4 |

## Connection Description

### 1. Voltage Sensor (ZMPT101B)
The analog output of the ZMPT101B voltage sensor is connected to GPIO 34 of the ESP32. It provides the voltage signal used for AC voltage measurement.

### 2. Current Sensor (ACS712)
The analog output of the ACS712 current sensor is connected to GPIO 35 of the ESP32. It provides the current signal used for load current measurement.

### 3. LCD Display
The 16×2 LCD with an I²C adapter is connected to the ESP32 using:
- SDA – GPIO 21
- SCL – GPIO 22

The I²C address configured in the firmware is `0x27`.

### 4. Reset Push Button
The push button is connected between GPIO 4 and GND. The ESP32 internal pull-up resistor is enabled using `INPUT_PULLUP`.

Pressing the button resets the stored energy consumption value.

## Power Supply

The ESP32 and associated modules are powered using a regulated supply. Sensor and display connections must follow their module voltage requirements and the ESP32's input limits.

## Notes

- GPIO assignments are based on the Arduino firmware configuration.
- Ensure that all connections are properly insulated and secured.
- AC voltage measurement connections must be handled with appropriate electrical isolation and protection by a qualified person.
