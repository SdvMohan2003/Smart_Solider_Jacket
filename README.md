Smart Soldier Strap – Health & Safety Monitoring System

A wearable embedded system designed to monitor a soldier’s vital signs, location, environmental hazards, and emergency status in real time.
The system uses Arduino Mega, Arduino Nano, GSM/GPS communication, and multiple biomedical + environmental sensors.

🔥 Project Features

Real-time Heart Rate & SpO₂ Monitoring (MAX30102)

Body Temperature Measurement (DS18B20)

Metal Detection (Metal sensor)

Gas/Smoke Detection (MQ2)

Orientation & Fall Detection (MPU6050)

Live Location Tracking (GPS)

Emergency Alerts via SMS (GSM)

LCD Display Output

SOS Button + Buzzer Alerts

Modular code architecture using Mega + Nano

📂 Project Folder Structure
Smart Soldier Strap – Health & Safety Monitoring System/
│
├── code/
│   ├── firmware for Arduino Mega
│   ├── firmware for Arduino Nano
│   └── sensor test codes
│
├── hardware/
│   ├── schematic.pdf
│   ├── circuit diagrams/
│   └── connections.txt
│
├── component_images/
│   ├── MAX30102.png
│   ├── Arduino Mega.png
│   ├── GSM Module.png
│   ├── GPS Module.png
│   ├── MPU6050.png
│   ├── DS18B20.png
│   ├── MQ2.png
│   ├── LiPo Battery.png
│   ├── Buck converter.png
│   └── OLED.png
│
├── final project images/
│   ├── strap photos/
│   └── testing images/
│
├── docs/
│   ├── smart soldier strap overview.docx
│   ├── project report.pdf
│   └── abstracts & documentation
│
└── README.md

🧰 Hardware Components

Arduino Mega 2560

Arduino Nano

MAX30102 Pulse Oximeter

DS18B20 Temperature Sensor

MQ2 Gas Sensor

MPU6050 Accelerometer + Gyro

Metal detection sensor

GPS module (NEO-6M / Generic)

GSM module (SIM800L / SIM900)

16×2 LCD Display

Buzzer + SOS Button

Li-Po Battery

Buck Converter

Complete pin-mapping is documented in hardware/connections.txt.

🧠 System Architecture Overview

Arduino Nano
→ Handles MAX30102 and DS18B20
→ Sends processed HR/SpO2/temp values → Mega via Serial

Arduino Mega
→ Main controller
→ Handles LCD, GSM, GPS, buzzer, metal sensor, SOS, MPU6050

GSM → Sends alerts
GPS → Provides coordinates
LCD → Displays live vitals

📡 Communication Flow
Nano → (HR, SpO2, Temperature) → Mega → LCD + GSM Alerts
Mega ← GPS Coordinates
Mega ← Metal/Gas/Motion Sensors
Mega → Emergency SMS + Buzzer

🚨 Alert Conditions

Alert triggers when:

Heart Rate < 50 or > 150 BPM

SpO₂ < 90%

Temperature > 38°C

Metal detected

Gas/smoke detected

Immobility / fall detected

SOS Button pressed

Alerts include:

LCD Warning

Buzzer Alarm

SMS via GSM

Live GPS Coordinates

🧪 Testing Images

Your /final project images/testing images folder includes:

Sensor testing on hand

Pulse oximeter live test

Serial monitor readings

Strap-on-table test setup

Wiring and module validation

📜 Documentation

Located inside /docs:

Overview Document

Full Project Report (PDF)

Abstract

Technical Documentation

🛠️ How to Upload Firmware
Arduino Nano:

Open code/firmware for Arduino Nano

Connect Nano

Select Tools → Board: Arduino Nano

Upload

Arduino Mega:

Open code/firmware for Arduino Mega

Connect Mega

Select Tools → Board: Arduino Mega 2560

Upload

🚀 Future Improvements

ESP32 Version (Cloud Sync)

Android App for Soldier Monitoring

AI Fall Detection

Encrypted Military Communication Layer

On-board data logging (SD Card)

🤝 Contributing

Pull requests welcome.
Ensure diagrams, code, and documentation follow repository standards.