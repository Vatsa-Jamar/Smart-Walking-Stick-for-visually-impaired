## Smart Walking Stick for Visually Impaired People

## Overview
The Smart Walking Stick is an assistive device designed to enhance the safety, independence, and confidence of visually impaired individuals.Traditional mobility aids fail to detect obstacles beyond immediate reach or identify ground-level hazards. This project upgrades the traditional cane by integrating multi-directional obstacle detection and real-time fall detection using an ESP32 microcontroller and embedded sensors.

## Key Features
***Multi-Directional Obstacle Detection:** Utilizes three HC-SR04 ultrasonic sensors positioned at the top, middle, and bottom of the stick for comprehensive spatial coverage (up to 50 cm).
***Real-Time Fall & Tip-Over Detection:** Integrates an MPU6050 accelerometer and gyroscope to continuously monitor orientation and sudden impacts, instantly identifying if the user has fallen or dropped the cane
* **Dynamic Audio Alerts:** A piezo buzzer provides real-time feedback. [cite_start]The beeping frequency dynamically increases as an obstacle gets closer, and emits a continuous tone in the event of a fall.
***Low-Cost & Portable:** Powered by a rechargeable battery, the system is compact, lightweight, and budget-friendly, making it suitable for daily use

## Hardware Components Used
***Microcontroller:** ESP32 (Offers built-in Wi-Fi/Bluetooth for future IoT enhancements) 
***Sensors:** 3x HC-SR04 Ultrasonic Sensors, 1x MPU6050 Accelerometer & Gyroscope 
***Alert System:** Passive Buzzer 
***Power:** 5V Rechargeable LiPo Battery 

## Folder Structure
smart-walking-stick/
│
├── README.md
├── code/
│   └── smart_stick.ino
│
├── images/
│   ├── project_setup.jpg
│
├── docs/
│   ├── Project_Report.pdf
│   └── Presentation.pptx
│
└── hardware/
    └── connections.txt

## Setup Instructions
1. **Hardware Assembly:** Mount the ESP32 and battery on the middle section of the stick.Attach the three ultrasonic sensors at the front-top, middle, and bottom levels. Wire the components as per the definitions in `code/smart_stick.ino`.
2. **Software Setup:** * Install the [Arduino IDE](https://www.arduino.cc/en/software).
   * Install the ESP32 board manager.
   * Go to **Library Manager** and install `Adafruit MPU6050` and `Adafruit Unified Sensor`
3. **Flashing the Code:** Connect the ESP32 to your PC, select the correct COM port, and upload `smart_stick.ino`.

## Future Scope
Future enhancements planned for this project include:
***IoT Integration:** Using the ESP32's Wi-Fi capabilities to send emergency fall alerts to caregivers via WhatsApp or Telegram.
***GPS & GSM Module:** For real-time location tracking and emergency response.
***Haptic Feedback:** Adding vibration motors for noisy environments where audio alerts might be missed.
