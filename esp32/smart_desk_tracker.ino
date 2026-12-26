#include <WiFi.h>
#include <HTTPClient.h>

// ===== Wi-Fi & Server Settings =====
#include "secrets.h"

// ===== HC-SR04 Pin Definitions =====
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;

// ===== Presence Detection Settings =====
const float BASE_DISTANCE_CM = 60.0;        // Your normal sitting distance (cm)
const float TOLERANCE_CM = 15.0;            // Allowed movement margin (+/- 15 cm)
const unsigned long AWAY_TIMEOUT_MS = 30000; // 30 seconds before confirming "away"
const unsigned long READ_INTERVAL_MS = 1000; // Read sensor every 1 second

String currentStatus = "away";
unsigned long outOfRangeSince = 0;
unsigned long lastReadTime = 0;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) {
    return -1.0; // No echo / invalid reading
  }
  return duration * 0.0343 / 2.0;
}

void sendEvent(String status, float distanceCm) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi disconnected. Cannot send event.");
    return;
  }

  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");

  String payload = "{\"status\":\"" + status + "\",\"distance_cm\":" + String(distanceCm, 1) + "}";
  int httpResponseCode = http.POST(payload);

  Serial.print("Sent: ");
  Serial.print(payload);
  Serial.print(" | HTTP Response: ");
  Serial.println(httpResponseCode);

  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected! ESP32 IP: " + WiFi.localIP().toString());
}

void loop() {
  if (millis() - lastReadTime < READ_INTERVAL_MS) {
    return;
  }
  lastReadTime = millis();

  float distance = readDistanceCm();
  if (distance <= 2.0 || distance >= 300.0) {
    return; // Ignore noisy/out-of-range sensor readings
  }

  bool inRange = (distance >= BASE_DISTANCE_CM - TOLERANCE_CM) &&
                 (distance <= BASE_DISTANCE_CM + TOLERANCE_CM);

  if (inRange) {
    outOfRangeSince = 0;
    if (currentStatus != "present") {
      currentStatus = "present";
      sendEvent(currentStatus, distance);
    }
  } else {
    if (outOfRangeSince == 0) {
      outOfRangeSince = millis();
    } else if (millis() - outOfRangeSince >= AWAY_TIMEOUT_MS) {
      if (currentStatus != "away") {
        currentStatus = "away";
        sendEvent(currentStatus, distance);
      }
    }
  }

  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.print(" cm | Status: ");
  Serial.println(currentStatus);
}