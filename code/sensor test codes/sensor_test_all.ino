/*
   SMART SOLDIER STRAP – SENSOR TEST CODE
   Tests all components individually:
   - MAX30102
   - DS18B20
   - Metal Sensor
   - Buzzer
   - SOS Button
   - GSM (AT Test)
   - GPS (Coordinates)
   - LCD 16x2
   - Compass (HMC5883L)
*/

#include <Wire.h>
#include <LiquidCrystal.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "MAX30105.h"
#include "heartRate.h"
#include <SoftwareSerial.h>

// -------------------- PIN DEFINITIONS --------------------
#define TEMP_PIN 7
#define METAL_PIN A0
#define BUZZER_PIN 6
#define SOS_BUTTON 5

SoftwareSerial gsm(16, 17);   // RX, TX
SoftwareSerial gps(18, 19);   // RX, TX

LiquidCrystal lcd(22, 23, 24, 25, 26, 27);

MAX30105 maxSensor;
OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

// -------------------- COMPASS (HMC5883L) ---------------
int HMC5883L_ADDR = 0x1E;

// -------------------- SETUP ----------------------------
void setup() {
  Serial.begin(9600);
  Wire.begin();

  // LCD
  lcd.begin(16, 2);
  lcd.print("Sensor Test Mode");
  delay(1500);

  // Temperature
  tempSensor.begin();

  // MAX30102 Sensor
  if (!maxSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 NOT FOUND!");
  } else {
    maxSensor.setup();
    Serial.println("MAX30102 Ready");
  }

  // Compass
  Wire.beginTransmission(HMC5883L_ADDR);
  Wire.write(0x00);
  Wire.write(0x70);
  Wire.endTransmission();

  Wire.beginTransmission(HMC5883L_ADDR);
  Wire.write(0x01);
  Wire.write(0xA0);
  Wire.endTransmission();

  Wire.beginTransmission(HMC5883L_ADDR);
  Wire.write(0x02);
  Wire.write(0x00);
  Wire.endTransmission();

  // GSM
  gsm.begin(9600);
  Serial.println("Testing GSM...");
  gsm.println("AT");
  delay(500);

  // GPS
  gps.begin(9600);

  pinMode(METAL_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SOS_BUTTON, INPUT_PULLUP);

  Serial.println("All sensors initialized.");
  delay(1000);
}

// -------------------- READ COMPASS ------------------------
void readCompass() {
  Wire.beginTransmission(HMC5883L_ADDR);
  Wire.write(0x03);
  Wire.endTransmission();

  Wire.requestFrom(HMC5883L_ADDR, 6);

  int x = Wire.read() << 8 | Wire.read();
  int z = Wire.read() << 8 | Wire.read();
  int y = Wire.read() << 8 | Wire.read();

  Serial.print("Compass X: "); Serial.print(x);
  Serial.print(" Y: "); Serial.print(y);
  Serial.print(" Z: "); Serial.println(z);
}

// -------------------- LOOP -----------------------------
void loop() {

  // -------- Temperature Test -----------
  tempSensor.requestTemperatures();
  float tempC = tempSensor.getTempCByIndex(0);
  Serial.print("TEMP: ");
  Serial.print(tempC);
  Serial.println(" °C");

  // -------- MAX30102 Test -------------
  long irValue = maxSensor.getIR();
  Serial.print("IR: ");
  Serial.println(irValue);

  // -------- Metal Sensor --------------
  int metalVal = digitalRead(METAL_PIN);
  Serial.print("METAL DETECTED (1/0): ");
  Serial.println(metalVal);

  // -------- Compass --------------------
  readCompass();

  // -------- SOS Button -----------------
  if (digitalRead(SOS_BUTTON) == LOW) {
    Serial.println("SOS BUTTON PRESSED!");
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // -------- GSM Test -------------------
  if (gsm.available()) {
    Serial.print("GSM: ");
    Serial.println(gsm.readString());
  }

  gsm.println("AT");
  delay(200);

  // -------- GPS Test --------------------
  if (gps.available()) {
    Serial.print("GPS DATA: ");
    Serial.println(gps.readString());
  }

  // -------- LCD Display -----------------
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(tempC);
  lcd.print(" M:");
  lcd.print(metalVal);

  lcd.setCursor(0, 1);
  lcd.print("IR:");
  lcd.print(irValue);

  delay(800);
}
