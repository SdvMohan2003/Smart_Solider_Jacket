🚀 Smart Soldier Strap – Health & Safety Monitoring System

A wearable IoT-based soldier safety system designed to monitor real-time vitals and environmental hazards during military operations.
The strap integrates biomedical sensors, environmental detectors, GPS tracking, GSM-based alerting, and fall/orientation detection — all processed using a distributed dual-microcontroller architecture (Arduino Mega + Arduino Nano).

<p align="center"> <img src="https://img.shields.io/badge/Platform-Arduino%20Mega%20%7C%20Nano-blue?style=for-the-badge"> <img src="https://img.shields.io/badge/Communication-GSM%20%7C%20GPS-green?style=for-the-badge"> <img src="https://img.shields.io/badge/Sensors-Health%20%7C%20Environment-red?style=for-the-badge"> <img src="https://img.shields.io/badge/Category-IoT%20%7C%20Embedded-yellow?style=for-the-badge"> <img src="https://img.shields.io/badge/Status-Completed-success?style=for-the-badge"> </p>
📘 Overview

The Smart Soldier Strap is a compact, lightweight health & safety monitoring system used to support soldiers during battlefield operations.
The system continuously tracks:

❤️ Heart Rate (BPM)

💨 SpO₂ Oxygen Levels

🌡️ Body Temperature

🧭 Orientation & Fall Detection

🔥 Gas Detection (MQ2)

🛰️ Real-Time GPS Coordinates

📩 Automatic Emergency SMS Alerts (GSM)

🛎 Manual SOS Button

📟 Live LCD Display Output

If any abnormal condition is detected (e.g., high temp, low heart rate, toxic gases, soldier fall), the system immediately sends an alert to the command center with live vitals + location coordinates.

⚙️ System Architecture
🔸 Distributed Microcontroller Design
Module	Microcontroller	Responsibility
Arduino Nano	MAX30102	Heart Rate + SpO₂ Processing
Arduino Mega 2560	Main CPU	Temperature, Gas, Orientation, GSM, GPS, LCD, Alerts

The Nano sends filtered heart-rate & SpO₂ data to Mega via Serial Communication.

📡 Key Features
⭐ Health Monitoring

MAX30102 → Heart Rate & SpO₂

DS18B20 → Body Temperature

⭐ Environmental Monitoring

MQ2 → Smoke, Gas, LPG detection

HMC5883L / MPU6050 → Direction, Tilt, Fall Detection

⭐ Communication

GSM (SIM800L) → SMS alerts with vitals

GPS (NEO-6M) → Live coordinates

⭐ Safety Alerts

Automatic alarms

Buzzer-based alerts

Manual SOS button

⭐ Output Display

16×2 LCD showing:
HR | SpO2 | Temp | Gas | Metal | Orientation

📁 Project Folder Structure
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
│   ├── abstract.pdf
│   └── documentation.pdf
│
├── requirements.txt
└── README.md

🔌 Hardware Components
🎯 Microcontrollers

Arduino Mega 2560

Arduino Nano

❤️ Biomedical

MAX30102 (Heart Rate + SpO₂)

DS18B20 (Body Temperature)

🌍 Navigation & Communication

NEO-6M GPS

SIM800L GSM Module

🧭 Orientation

MPU6050 / HMC5883L (Accelerometer + Gyro + Compass)

🔥 Environment

MQ2 Gas Sensor

Metal Detection Sensor

🔋 Power

Li-Po Battery

Buck Converter 5V

📟 Display

16×2 LCD (I2C or parallel based on configuration)

🧠 How the System Works

1️⃣ Nano reads MAX30102 data
→ Calculates heart rate & SpO₂
→ Sends results to Mega via Software Serial

2️⃣ Mega reads:

Temperature

Gas levels

Orientation

Metal detection

GPS coordinates

3️⃣ LCD displays soldier vitals in real time

4️⃣ If any abnormal reading is detected:

Buzzer ON

GSM sends SMS:

ALERT!
HR: 82 BPM
SpO2: 94%
TEMP: 39.2°C
Gas: HIGH
Location: 17.433°N, 78.395°E


5️⃣ Manual SOS button sends immediate distress message with GPS.

📂 Code Included
📄 Arduino Nano — MAX30102 Processing

max30102_nano.ino

Reads IR values, detects heartbeat, calculates BPM

Sends data to Mega

📄 Arduino Mega — Main Controller

smart_soldier_mega.ino

Reads all sensors

Displays data

Handles SMS/GPS

Applies alert logic

📄 Sensor Test Codes

sensor_test_all.ino

Individual testing for troubleshooting

📸 Testing Images

Includes real-looking generated images of:

Strap testing on table

MAX30102 readings on Serial Monitor

LCD output

Hardware configuration

Sensor testing

(All under: final project images/testing images/)

🧵 Diagrams (hardware/circuit diagrams folder)

Power Distribution Diagram

GSM + GPS Connection Diagram

LCD Pinout Diagram

Sensor Block Diagram

Communication Flow Diagram

Schematic (PDF)

📝 Documentation

Located under docs/:

Abstract

Full project report (PDF)

Smart Soldier Overview

Technical documentation

🚀 Future Improvements

WiFi-enabled cloud dashboard

LoRa-based long-range communication

Solar-powered strap

AI-based fall classification

Real-time mobile app monitoring

❤️ Contributors

SdvMohan2003
Developer • Embedded Enthusiast • ECE Engineer
