# Hardware Components List

The Smart Energy Meter uses the following hardware components for electricity monitoring and data processing.

| S. No. | Component | Quantity | Purpose |
|---|---|---:|---|
| 1 | ESP32 Development Board | 1 | Main controller for sensor data processing and Wi-Fi communication |
| 2 | ZMPT101B Voltage Sensor | 1 | Measures AC supply voltage |
| 3 | ACS712-30A Current Sensor | 1 | Measures load current |
| 4 | 16×2 LCD with I²C Module | 1 | Displays electrical parameters locally |
| 5 | Push Button | 1 | Resets stored energy readings |
| 6 | Regulated 5V Power Supply | 1 | Supplies power to the circuit |
| 7 | Breadboard | 1 | Supports circuit assembly |
| 8 | Jumper Wires | As required | Connects the hardware components |
| 9 | Bulb | 1 | Acts as the test load |

## Component Description

- **ESP32:** Processes sensor readings and communicates with the Blynk IoT platform.
- **ZMPT101B:** Provides voltage measurements to the controller.
- **ACS712:** Provides current measurements to the controller.
- **LCD:** Displays voltage, current, power, energy consumption and estimated cost.
- **Push Button:** Allows stored energy data to be reset.
- **Power Supply:** Provides the required operating power.
- **Breadboard and Jumper Wires:** Used for connecting the circuit components.
- **Bulb:** Used to test the energy monitoring system.

## Note

The bulb is used as a test load to observe the system's energy monitoring functionality.
