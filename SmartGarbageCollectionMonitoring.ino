
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// WiFi credentials
const char* WIFI_SSID = "wifiname";
const char* WIFI_PASSWORD = "wifipassword";

// KiwisIoT dashboard topic ID
const char* DASHBOARD_TOPIC_ID = "dash_ID";

// Hardware pins
#define BUZZER_PIN D5

Adafruit_MPU6050 mpu6050;

// KiwisIoT connection
KiwisIoT kiwisiot(WIFI_SSID, WIFI_PASSWORD, DASHBOARD_TOPIC_ID);

// Thresholds in m/s^2
const float NORMAL_LIMIT = 1.2;
const float ROUGH_LIMIT = 3.0;

unsigned long previousTime = 0;
const unsigned long SEND_INTERVAL = 2000;

float xAxis, yAxis, zAxis;
float vibrationIntensity;
int roadStatus;
String roadCondition;

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize I2C
  Wire.begin(D2, D1);

  // Initialize MPU6050
  if (!mpu6050.begin()) {
    Serial.println("MPU6050 not detected!");
    while (true) {
      digitalWrite(BUZZER_PIN, LOW);
      delay(1000);
    }
  }

  Serial.println("MPU6050 Connected!");

  mpu6050.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu6050.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("Road Condition Monitoring Started");
}

void loop() {
  kiwisiot.run();

  sensors_event_t acceleration;
  sensors_event_t gyro;
  sensors_event_t temperature;

  mpu6050.getEvent(&acceleration, &gyro, &temperature);

  // Read acceleration
  xAxis = acceleration.acceleration.x;
  yAxis = acceleration.acceleration.y;
  zAxis = acceleration.acceleration.z;

  // Calculate vibration intensity
  float totalAcceleration = sqrt(
    xAxis * xAxis +
    yAxis * yAxis +
    zAxis * zAxis
  );

  // Remove approximate gravity value
  vibrationIntensity = abs(totalAcceleration - 9.81);

  // Classify road condition
  if (vibrationIntensity < NORMAL_LIMIT) {
    roadStatus = 0;
    roadCondition = "NORMAL";
  }
  else if (vibrationIntensity < ROUGH_LIMIT) {
    roadStatus = 1;
    roadCondition = "MEDIUM";
  }
  else {
    roadStatus = 2;
    roadCondition = "ROUGH";
  }

  // Buzzer alert for rough vibration
  if (roadStatus == 2) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Send data every 2 seconds
  if (millis() - previousTime >= SEND_INTERVAL) {
    previousTime = millis();

    Serial.println();
    Serial.println("===== ROAD CONDITION MONITOR =====");

    Serial.print("X Acceleration: ");
    Serial.println(xAxis);

    Serial.print("Y Acceleration: ");
    Serial.println(yAxis);

    Serial.print("Z Acceleration: ");
    Serial.println(zAxis);

    Serial.print("Vibration Intensity: ");
    Serial.println(vibrationIntensity);

    Serial.print("Road Condition: ");
    Serial.println(roadCondition);

    Serial.println("=================================");

    // Send values to KiwisIoT
    kiwisiot.send("0", String(xAxis, 2));
    kiwisiot.send("1", String(yAxis, 2));
    kiwisiot.send("2", String(zAxis, 2));
    kiwisiot.send("3", String(vibrationIntensity, 2));
    kiwisiot.send("4", String(roadStatus));
  }

  delay(50);
}
