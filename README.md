# SmartCropIoT: Revolutionizing Crop Irrigation with Machine Learning and IoT

## Project Overview

SmartCropIoT is an innovative smart irrigation solution that harnesses the power of the Internet of Things (IoT) and cutting-edge machine learning algorithms to transform crop irrigation practices. By detecting real-time soil moisture levels and making accurate predictions, our system ensures crops receive the right amount of water at the optimal time.

## Key Features

- **Real-time Monitoring:** Remotely monitor your fields for crucial properties such as temperature, humidity, and soil moisture levels.
- **Predictive Insights:** Utilize machine learning algorithms to forecast future soil moisture levels and optimize watering schedules.
- **Water Conservation:** Efficiently use water resources, reducing waste and environmental impact.
- **Improved Crop Yield:** Achieve higher yields and healthier crops by providing optimal irrigation conditions.
- **Data-Driven Decisions:** Make informed decisions based on accurate sensor data and reliable machine learning models.
- **Automated Control:** Automatic irrigation system activation based on sensor readings and Firebase control.

## Hardware Requirements

### Components Needed:
- ESP32 Development Boards (x2) - One for client node, one for server node
- DHT22 Temperature and Humidity Sensor
- Soil Moisture Sensor
- pH Sensor
- Servo Motor (for irrigation control)
- Jumper wires and breadboard
- Power supply for ESP32 boards

### Pin Connections:

#### Client Node (ESP32 #1):
- DHT22 Sensor: Digital Pin 15
- Soil Moisture Sensor: Analog Pin 2
- pH Sensor: Analog Pin 13

#### Server Node (ESP32 #2):
- Servo Motor: Digital Pin 2

## Software Requirements

### Arduino Libraries:
- WiFi.h (built-in)
- HTTPClient.h (built-in)
- WebServer.h (built-in)
- Firebase_ESP_Client.h
- ESP32Servo.h
- DHT sensor library

### Installation:
1. Install Arduino IDE
2. Add ESP32 board support
3. Install required libraries through Library Manager
4. Install Firebase ESP Client library from GitHub

## Setup Instructions

### 1. Firebase Setup:
1. Create a Firebase account at https://console.firebase.google.com
2. Create a new project
3. Enable Realtime Database
4. Copy your API Key and Database URL
5. Update the credentials in `server3/server3.ino`

### 2. WiFi Configuration:
Update the WiFi credentials in both Arduino files:
```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
```

### 3. Hardware Setup:
1. Connect all sensors to the client ESP32 as per pin configuration
2. Connect servo motor to the server ESP32
3. Power up both boards

### 4. Upload Code:
1. Open `client3/client3.ino` in Arduino IDE
2. Select ESP32 board and correct COM port
3. Upload to client ESP32
4. Open `server3/server3.ino`
5. Upload to server ESP32

### 5. System Operation:
1. The server ESP32 will create a WiFi access point named "abcd"
2. The client ESP32 will connect to this access point
3. Sensor data is automatically transmitted every 2 seconds
4. Data is stored in Firebase Realtime Database
5. Irrigation can be controlled by setting `test/motor` to 1 in Firebase

## Technical Details

- **Sensor Calibration:** Our system ensures high accuracy by calibrating sensors for precise data collection.
- **Supervised Learning:** SmartCropIoT employs advanced supervised learning models, including the powerful Feedforward Neural Network (FNN) and Random Forest algorithms, to deliver superior prediction accuracy.
- **Results Proven:** Extensive experiments demonstrate the FNN model and Random Forest outperform other models, guaranteeing the most reliable outcomes.

## Data Structure in Firebase

The system stores data in the following structure:
```
test/
├── humidity (float)
├── temperature_in_C (float)
├── temperature_in_F (float)
├── heatindex_in_C (float)
├── moisture (float)
├── phValue (float)
└── motor (int) - Control irrigation (0=off, 1=on)
```

## Machine Learning

The project includes a Jupyter notebook (`ML_NB.ipynb`) containing:
- Data preprocessing and cleaning
- Feature engineering
- Model training with FNN and Random Forest
- Performance evaluation and comparison
- Predictive analytics for irrigation optimization

## Troubleshooting

### Common Issues:
1. **WiFi Connection Failed:** Check SSID and password credentials
2. **Firebase Connection Error:** Verify API key and database URL
3. **Sensor Reading Issues:** Check wire connections and sensor power
4. **Servo Not Working:** Ensure proper pin connection and power supply

### Serial Monitor Debugging:
- Use baud rate 9600 for both client and server
- Monitor client for sensor readings and WiFi status
- Monitor server for Firebase connection and data storage

## Getting Started

Follow the steps in the documentation to set up SmartCropIoT for your farm and witness the transformation in crop irrigation practices. Maximize yields, conserve water, and boost agricultural productivity with our cutting-edge smart irrigation solution.

## Keywords

IoT, Machine Learning, Smart Irrigation, Soil Moisture, FNN, Random Forest, Water Conservation, Crop Yield, Precision Farming, ESP32, Firebase, DHT22.

## License

This project is open-source and available under the MIT License.

---

Join us in revolutionizing agriculture with SmartCropIoT. Let's create a sustainable future together! 🌱🚀
