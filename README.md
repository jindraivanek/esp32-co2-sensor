# CO2 sensor on ESP-32

## Features
- display CO2 and TVOC values
- sends data to MQTT (fremqtt.com used as PoC)

<img width="886" height="1158" alt="image" src="https://github.com/user-attachments/assets/97b9364b-0b8d-4093-930c-641763d3a0e6" />

## Build
- Arduino IDE 2 (tested on 2.3.10)
- Install ESP32 boards support: https://espressif.github.io/arduino-esp32/
- Install libraries:
  - ArduinoMqttClient
  - Adafruit SSD1306
  - SparkFun SGP30 Arduino Library
- change WiFi secrets

## HW
- Board: `DOIT ESP32 DEVKIT V1` from LAFVIN Basic Starter Kit for ESP32 https://www.amazon.de/dp/B0CTMQQ1W4
- Display: `SSD1306` from LAFVIN Basic Starter Kit for ESP32 https://www.amazon.de/dp/B0CTMQQ1W4
- Sensor: Adafruit SGP30 Eco2 https://www.amazon.de/dp/B0C4RPNB9H
