# Setup and Installation Guide

## 1. Requirements

### Hardware
- ESP32 Development Board
- ZMPT101B Voltage Sensor
- ACS712-30A Current Sensor
- 16×2 LCD with I2C
- Push Button
- Breadboard and Jumper Wires
- Regulated 5V Power Supply

### Software
- Arduino IDE
- ESP32 Board Support Package
- Required Arduino Libraries:
  - EmonLib
  - Blynk
  - LiquidCrystal_I2C

## 2. Hardware Connections

Refer to [Hardware Connections](../hardware/connections.md) for the pin configuration.

## 3. Software Setup

1. Install the Arduino IDE.
2. Install ESP32 board support.
3. Install the required libraries.
4. Open `src/smart_energy_meter.ino`.

## 4. Configure Credentials

Update the following placeholders in the source code:

- Blynk Template ID
- Blynk Template Name
- Blynk Authentication Token
- Wi-Fi Name
- Wi-Fi Password

Do not upload personal credentials to GitHub.

## 5. Upload the Program

1. Connect the ESP32 to your computer.
2. Select the appropriate ESP32 board and COM port.
3. Verify and upload the program.
4. Open the Serial Monitor to observe readings.

## 6. Dashboard Setup

Configure the Blynk dashboard using the virtual pins V0 to V4.

Refer to the main README for the parameter mapping.

## 7. Safety Precautions

- Handle AC connections carefully.
- Use proper isolation and protection.
- Do not touch exposed AC connections while powered.
- Seek qualified assistance for mains wiring.
