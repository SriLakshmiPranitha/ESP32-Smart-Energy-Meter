#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Energy Meter"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include "EmonLib.h"
#include <EEPROM.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

// ---------------- WIFI CONFIGURATION ----------------

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// ---------------- LCD CONFIGURATION ----------------

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- GPIO CONFIGURATION ----------------

const int voltagePin = 34;
const int currentPin = 35;

const int lcdSDA = 21;
const int lcdSCL = 22;

// ---------------- SENSOR CALIBRATION ----------------

// Initial values from the GitHub project.
// These MUST be calibrated with your actual sensors.

const float vCalibration = 41.5;
const float currCalibration = 1.80;
const float phaseShift = 1.7;

// ---------------- ENERGY MONITOR ----------------

EnergyMonitor emon;
BlynkTimer timer;

// ---------------- ENERGY VARIABLES ----------------

float voltage = 0.0;
float current = 0.0;
float power = 0.0;
float kWh = 0.0;
float cost = 0.0;

// Example tariff: Rs. 6.50 per kWh.
// Replace with your applicable tariff.

const float ratePerkWh = 6.5;

// ---------------- EEPROM CONFIGURATION ----------------

#define EEPROM_SIZE 64
const int addrKWh = 0;

// ---------------- LCD DISPLAY PAGE ----------------

int displayPage = 0;

// ---------------- RESET BUTTON ----------------

// Requires a physical push button between GPIO 4 and GND.

const int resetButtonPin = 4;
bool previousButtonState = HIGH;
unsigned long lastButtonTime = 0;

// ---------------- TIME TRACKING ----------------

unsigned long lastMillis = 0;

// ---------------- FUNCTION DECLARATIONS ----------------

void sendEnergyDataToBlynk();
void readEnergyDataFromEEPROM();
void saveEnergyDataToEEPROM();
void updateLCD();
void changeDisplayPage();
void checkResetButton();
void resetEnergyData();

// =====================================================
// SETUP
// =====================================================

void setup()
{
  Serial.begin(115200);

  // Initialize LCD I2C
  Wire.begin(lcdSDA, lcdSCL);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Energy");
  lcd.setCursor(0, 1);
  lcd.print("Meter Starting");

  // Initialize EEPROM
  EEPROM.begin(EEPROM_SIZE);

  // Read previously stored energy
  readEnergyDataFromEEPROM();

  // Initialize reset button
  pinMode(resetButtonPin, INPUT_PULLUP);

  // Initialize sensors
  emon.voltage(voltagePin, vCalibration, phaseShift);
  emon.current(currentPin, currCalibration);

  // Connect to Blynk and WiFi
  lcd.clear();
  lcd.print("Connecting WiFi");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.print("Connected!");

  lastMillis = millis();

  // Schedule tasks
  timer.setInterval(2000L, sendEnergyDataToBlynk);
  timer.setInterval(2000L, changeDisplayPage);
  timer.setInterval(100L, checkResetButton);

  delay(1000);
  lcd.clear();
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop()
{
  Blynk.run();
  timer.run();
}

// =====================================================
// MEASURE ENERGY AND SEND DATA TO BLYNK
// =====================================================

void sendEnergyDataToBlynk()
{
  // Measure voltage, current and power
  emon.calcVI(20, 2000);

  voltage = emon.Vrms;
  current = emon.Irms;

  // Active power in watts
  power = emon.realPower;

  // Calculate elapsed time in hours
  unsigned long currentMillis = millis();

  float elapsedHours =
    (currentMillis - lastMillis) / 3600000.0;

  lastMillis = currentMillis;

  // Calculate energy in kWh
  if (power > 0 && isfinite(power))
  {
    kWh += (power * elapsedHours) / 1000.0;
  }

  // Calculate estimated electricity cost
  cost = kWh * ratePerkWh;

  // Save energy data
  saveEnergyDataToEEPROM();

  // Send readings to Blynk
  Blynk.virtualWrite(V0, voltage);
  Blynk.virtualWrite(V1, current);
  Blynk.virtualWrite(V2, power);
  Blynk.virtualWrite(V3, kWh);
  Blynk.virtualWrite(V4, cost);

  // Display readings in Serial Monitor
  Serial.println("----------------------");

  Serial.print("Voltage: ");
  Serial.println(voltage);

  Serial.print("Current: ");
  Serial.println(current);

  Serial.print("Power: ");
  Serial.println(power);

  Serial.print("Energy: ");
  Serial.println(kWh);

  Serial.print("Cost: ");
  Serial.println(cost);

  updateLCD();
}

// =====================================================
// READ ENERGY DATA FROM EEPROM
// =====================================================

void readEnergyDataFromEEPROM()
{
  EEPROM.get(addrKWh, kWh);

  if (!isfinite(kWh) || kWh < 0)
  {
    kWh = 0.0;
  }

  cost = kWh * ratePerkWh;
}

// =====================================================
// SAVE ENERGY DATA TO EEPROM
// =====================================================

void saveEnergyDataToEEPROM()
{
  EEPROM.put(addrKWh, kWh);
  EEPROM.commit();
}

// =====================================================
// UPDATE LCD DISPLAY
// =====================================================

void updateLCD()
{
  lcd.clear();

  if (displayPage == 0)
  {
    lcd.setCursor(0, 0);
    lcd.print("V:");
    lcd.print(voltage, 1);

    lcd.print(" I:");
    lcd.print(current, 2);

    lcd.setCursor(0, 1);
    lcd.print("P:");
    lcd.print(power, 1);
    lcd.print(" W");
  }
  else
  {
    lcd.setCursor(0, 0);
    lcd.print("Energy:");
    lcd.print(kWh, 3);
    lcd.print("kWh");

    lcd.setCursor(0, 1);
    lcd.print("Cost:Rs.");
    lcd.print(cost, 2);
  }
}

// =====================================================
// CHANGE LCD DISPLAY PAGE
// =====================================================

void changeDisplayPage()
{
  displayPage = (displayPage + 1) % 2;
  updateLCD();
}

// =====================================================
// CHECK RESET BUTTON
// =====================================================

void checkResetButton()
{
  bool buttonState = digitalRead(resetButtonPin);

  if (buttonState == LOW &&
      previousButtonState == HIGH &&
      millis() - lastButtonTime > 300)
  {
    resetEnergyData();
    lastButtonTime = millis();
  }

  previousButtonState = buttonState;
}

// =====================================================
// RESET ENERGY DATA
// =====================================================

void resetEnergyData()
{
  kWh = 0.0;
  cost = 0.0;

  saveEnergyDataToEEPROM();

  Serial.println("Energy data reset");

  updateLCD();
}
