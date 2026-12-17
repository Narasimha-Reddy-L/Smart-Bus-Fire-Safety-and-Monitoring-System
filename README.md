# Smart-Bus-Fire-Safety-and-Monitoring-System
👨‍💻 Author Details

Narasimha Reddy Lingamdinne

🎓 B.Tech – Electrical & Electronics Engineering (EEE) Graduated

💻 Current Learning: Embedded System Design

📫 Connect With Me LinkedIn: www.linkedin.com/in/narasimha-reddy-lingamdinne-3770b5334
## Project Overview

The Smart Bus Fire Safety and Monitoring System is an IoT-based vehicle safety solution designed to detect fire, smoke, alcohol consumption, and obstacles in public transport vehicles.

The system uses ESP32 and ESP8266 microcontrollers to monitor vehicle conditions, provide automatic safety responses, and send emergency alerts.

## Hardware Components

- ESP32 Development Board
- ESP8266 NodeMCU
- Flame Sensor
- MQ-2 Smoke Sensor
- MQ-3 Alcohol Sensor
- DHT11 Temperature and Humidity Sensor
- HC-SR04 Ultrasonic Sensor
- GPS Module (NEO-6M)
- ESP32-CAM
- Relay Modules
- DC Motor and Motor Driver
- Buzzer
- Power Supply

## Technologies Used

- Embedded C
- Arduino IDE
- ESP32
- ESP8266
- IoT
- Blynk IoT Platform
- GPS Communication

## System Architecture

The project is divided into two major subsystems.

### 1. Fire Safety and Environmental Monitoring (ESP32)

- Detects fire using a flame sensor.
- Monitors smoke using the MQ-2 sensor.
- Measures temperature and humidity using DHT11.
- Activates an exhaust fan when smoke is detected.
- Activates a water pump and buzzer when fire is detected.
- Uses GPS to obtain the vehicle's location during emergencies.
- Uses ESP32-CAM for visual monitoring.
- Sends monitoring information through the Blynk platform.

### 2. Driver Safety and Vehicle Control (ESP8266)

- Detects alcohol consumption using the MQ-3 sensor.
- Monitors nearby obstacles using the HC-SR04 ultrasonic sensor.
- Controls vehicle motor speed based on alcohol detection.
- Reduces motor speed when an obstacle is detected at a distance.
- Stops the motor when an obstacle is too close.
- Provides a manual testing button.

## Working Principle

The system continuously monitors vehicle conditions through connected sensors.

When abnormal conditions are detected, the corresponding microcontroller activates safety mechanisms such as alarms, relays, fan control, water pump operation, and motor speed control.

GPS and IoT connectivity support emergency location tracking and remote monitoring.

## Testing

The prototype was tested under different simulated fire, smoke, temperature, alcohol, and obstacle conditions to verify sensor responses and safety actions.

## Applications

- Public Transport Vehicles
- School Buses
- Passenger Transport Systems
- Vehicle Safety Monitoring

## Future Enhancements

- Cloud-based data logging.
- Advanced driver monitoring.
- Real-time emergency notifications.
- Improved vehicle safety automation.

## Project Information

**Domain:** Embedded Systems and IoT

**Microcontrollers:** ESP32 and ESP8266

**Development Environment:** Arduino IDE

**Project Duration:** 2025–2026

**Project Type:** Final Year Engineering Project
