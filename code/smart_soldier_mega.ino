#include <LiquidCrystal.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <SoftwareSerial.h>

// PIN SETUP
#define TEMP_PIN 7
#define METAL_PIN A0
#define BUZZER 6
#define SOS_BUTTON 5

// LCD (connected as per schematic)
LiquidCrystal lcd(22, 23, 24, 25, 26, 27);

// DS18B20
OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

// GSM + GPS
SoftwareSerial gsm(16, 17); // RX2 TX2
SoftwareSerial gps(18, 19); // RX1 TX1

String hr, spo2;

// FUNCTIONS
void sendSMS(String msg) {
  gsm.println("AT+CMGF=1");
  delay(500);
  gsm.println("AT+CMGS=\"+9100000000\"");
  delay(500);
  gsm.println(msg);
  delay(500);
  gsm.write(26);
}

void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
  gps.begin(9600);

  sensors.begin();
  lcd.begin(16, 2);

  pinMode(METAL_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(SOS_BUTTON, INPUT_PULLUP);

  lcd.print("Smart Soldier Strap");
  delay(2000);
}

void loop() {

  // Read data from Arduino Nano
  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');
    hr = data.substring(0, data.indexOf(','));
    spo2 = data.substring(data.indexOf(',') + 1);
  }

  sensors.requestTemperatures();
  float temp = sensors.getTempCByIndex(0);

  int metal = digitalRead(METAL_PIN);

  // Display on LCD
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("HR:");
  lcd.print(hr);
  lcd.print(" SpO2:");
  lcd.print(spo2);

  lcd.setCursor(0,1);
  lcd.print("Temp:");
  lcd.print(temp);
  lcd.print("C M:");
  lcd.print(metal);

  // Alert conditions
  if (temp > 38 || metal == 1 || hr.toInt() < 50 || hr.toInt() > 150) {
    digitalWrite(BUZZER, HIGH);

    String alertMsg = 
      "ALERT!\nHR:" + hr +
      " SPO2:" + spo2 +
      " T:" + String(temp) +
      " Metal:" + String(metal);

    sendSMS(alertMsg);
  } else {
    digitalWrite(BUZZER, LOW);
  }

  // SOS BUTTON
  if (digitalRead(SOS_BUTTON) == LOW) {
    sendSMS("EMERGENCY! Soldier pressed SOS button.");
  }

  delay(500);
}
