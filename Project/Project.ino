#include <Wire.h>
#include <RTClib.h>
#include "DHT.h"

// Actuator pins
#define FAN_PIN1      7
#define FAN_PIN2      10   
#define LIGHT_PIN     6
#define PELTIER       9
#define PELTIER_FAN1  8
#define PELTIER_FAN2  4
#define WATER_PUMP    5

// Sensor pins
#define DHTPIN        2
#define DHTTYPE       DHT11
#define SOIL_SENSOR   A0

RTC_DS3231 rtc;
DHT dht(DHTPIN, DHTTYPE);

// Timing variables for RTC-based fans
unsigned long lastFanToggle = 0;
bool rtcFansOn = false;

// Manual override flag
bool manualOverride = false;

void setup() {
  Serial.begin(9600);

  pinMode(FAN_PIN1, OUTPUT);
  pinMode(FAN_PIN2, OUTPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(PELTIER, OUTPUT);
  pinMode(PELTIER_FAN1, OUTPUT);
  pinMode(PELTIER_FAN2, OUTPUT);
  pinMode(WATER_PUMP, OUTPUT);

  pinMode(SOIL_SENSOR, INPUT);

  if (!rtc.begin()) {
    Serial.println("❗ RTC not found");
    while (1);
  }
  if (rtc.lostPower()) {
    Serial.println("⚠️ RTC lost power, setting default time");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  dht.begin();
  Serial.println("🌿 Smart Agriculture System Started");
  Serial.println("Type 'yes' to START all processes, 'no' to STOP all processes.");
}

void loop() {
  // Check for manual override input
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.equalsIgnoreCase("yes")) {
      manualOverride = true;
      Serial.println("🔧 Manual override ENABLED: All processes running");
    } else if (input.equalsIgnoreCase("no")) {
      manualOverride = false;
      Serial.println("🔧 Manual override DISABLED: All processes stopped");
    }
  }

  // Read sensors
  int soilValue = analogRead(SOIL_SENSOR);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  DateTime now = rtc.now();

  // --- Control logic ---
  if (manualOverride) {
    // Force everything ON
    analogWrite(PELTIER, 255);
    analogWrite(PELTIER_FAN1, 255);
    analogWrite(PELTIER_FAN2, 255);
    analogWrite(WATER_PUMP, 120);
    analogWrite(LIGHT_PIN, 128); // medium brightness
    analogWrite(FAN_PIN1, 255);
    analogWrite(FAN_PIN2, 255);
  } else {
    // Force everything OFF
    analogWrite(PELTIER, 0);
    analogWrite(PELTIER_FAN1, 0);
    analogWrite(PELTIER_FAN2, 0);
    analogWrite(WATER_PUMP, 0);
    analogWrite(LIGHT_PIN, 0);
    analogWrite(FAN_PIN1, 0);
    analogWrite(FAN_PIN2, 0);
  }

  // --- Human-readable output ---
  Serial.print("🌱 Soil moisture: "); Serial.println(soilValue);
  Serial.print("🌡️ Temperature: "); Serial.print(temperature); Serial.println(" °C");
  Serial.print("💧 Humidity: "); Serial.print(humidity); Serial.println(" %");
  Serial.print("⏰ Time: "); Serial.print(now.hour()); Serial.print(":"); Serial.println(now.minute());
  Serial.print("Manual Override: "); Serial.println(manualOverride ? "ON (All running)" : "OFF (All stopped)");
  Serial.println("-----------------------------");

  // --- CSV output (soil,temp,humidity,hour,override) ---
  Serial.print(soilValue); Serial.print(",");
  Serial.print(temperature); Serial.print(",");
  Serial.print(humidity); Serial.print(",");
  Serial.print(now.hour()); Serial.print(",");
  Serial.println(manualOverride ? 1 : 0);

  delay(5000);
}