# Smart-Garbage-Collection-Monitoring-Using-ESP8266-and-KiwisIoT
IoT-based smart garbage collection monitoring system using NodeMCU ESP8266, HC-SR04 ultrasonic sensor, red, yellow, and green LED indicators with real-time waste level monitoring through KiwisIoT.
Smart Garbage Collection Monitoring Using ESP8266 and KiwisIoT

About the Project

Smart Garbage Collection Monitoring is an IoT-based project developed using NodeMCU ESP8266 and an HC-SR04 ultrasonic sensor.

The ultrasonic sensor measures the distance between the sensor and the garbage surface inside the waste bin. Based on the measured distance, the ESP8266 calculates the garbage level percentage.

The system uses three LED indicators to display the waste bin condition:

Green LED indicates a low garbage level.

Yellow LED indicates a medium garbage level.

Red LED indicates a high garbage level.

The collected sensor data is transmitted through Wi-Fi to the KiwisIoT cloud platform, allowing users to monitor garbage levels remotely.

Component Connections

HC-SR04 Ultrasonic Sensor

Component

NodeMCU Pin

HC-SR04 VCC

VIN (5V)

HC-SR04 GND

GND

HC-SR04 TRIG

D5

HC-SR04 ECHO

D6 through voltage divider

ECHO Voltage Divider

Connect a 1kΩ resistor between HC-SR04 ECHO and D6.

Connect a 2kΩ resistor between D6 and GND.

Important: Never connect the HC-SR04 ECHO pin directly to the ESP8266 GPIO. Use a voltage divider to reduce the 5V signal to approximately 3.3V.

LED Connections

Component

NodeMCU Pin

Green LED (+)

D1

Yellow LED (+)

D2

Red LED (+)

D7

Common LED (-)

GND through individual resistors

Use individual 220Ω–330Ω resistors for the LEDs.

Working Process

The HC-SR04 ultrasonic sensor measures the distance between the sensor and the garbage surface.

NodeMCU ESP8266 receives the distance measurement.

The ESP8266 calculates the garbage level percentage using the configured bin height.

Green LED indicates a low garbage level (0–49%).

Yellow LED indicates a medium garbage level (50–79%).

Red LED indicates a high garbage level (80–100%).

The ESP8266 sends distance, garbage level, and bin status to the KiwisIoT dashboard through Wi-Fi.

KiwisIoT Dashboard Output

The project connects to the KiwisIoT IoT platform for real-time monitoring.

Channel 0: Distance (cm)

Channel 1: Garbage Level (%)

Channel 2: Bin Status (0, 1, or 2)

Bin Status:

0 – LOW

1 – MEDIUM

2 – FULL

The dashboard allows users to monitor waste levels remotely and identify bins that require garbage collection.

Default Configuration

Bin Height: 30 cm

LOW: 0–49%

MEDIUM: 50–79%

FULL: 80–100%

Data Upload Interval: 3 seconds

The bin height and thresholds can be modified according to the actual waste bin dimensions.

Project Applications

Smart city waste management.

Residential waste monitoring.

Schools and colleges.

Public garbage collection systems.

Shopping malls and commercial buildings.

Smart waste management solutions.

Conclusion

This project demonstrates how IoT technology can improve waste management through automatic garbage level monitoring.

By combining NodeMCU ESP8266, HC-SR04 ultrasonic sensor, LED indicators, and KiwisIoT, the system provides a simple and affordable solution for monitoring waste bins remotely.

The project helps identify bins that require collection and reduces the need for frequent manual inspection.

Project Link:https://www.hackster.io/prakatheesh2105/smart-garbage-collection-monitoring-using-esp8266-kiwisiot-4dd157

👉 KiwisIoT Platform

Learn More

Explore the KiwisIoT platform to connect your IoT devices and build your own real-time monitoring dashboards.

👉 https://kiwisiot.in/

Explore More Projects

Looking for more IoT project ideas? Visit the KiwisIoT Projects GitHub Repository to explore different project examples and implementations.

👉 https://github.com/Kiwistron/KiwisIoT-Projects
