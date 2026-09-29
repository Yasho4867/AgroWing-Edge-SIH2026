/*
 * ==============================================================================
 * SIH 2026 - SMART AGRICULTURAL SYSTEM (PROBLEM STATEMENT: PS 26180)
 * Edge Microcontroller Firmware: ESP32 Closed-Loop Field Actuator & Sensor Bridge
 * ==============================================================================
 * 
 * Hardware Compatibility:
 * - Any standard ESP32 DevKit (ESP32-WROOM-32, NodeMCU-32S, ESP32-S3)
 * - USB Connection to Master System Command Center via WebSerial (115200 Baud)
 * 
 * Pin Configuration:
 * - GPIO 2  : Status LED (Blinks on AI heartbeat, solid on threat)
 * - GPIO 4  : Relay 1 - Precision Irrigation Pump (Active LOW or HIGH)
 * - GPIO 5  : Relay 2 - Precision Agro-Chemical Spot-Spray Solenoid
 * - GPIO 18 : Piezo Buzzer (Chirps on Early Blight / Pest Invasion)
 * - GPIO 21 : SDA (Optional I2C OLED Display 128x64 SSD1306)
 * - GPIO 22 : SCL (Optional I2C OLED Display 128x64 SSD1306)
 * - GPIO 34 : Analog Input (Optional Capacitive Soil Moisture Sensor v1.2)
 * - GPIO 35 : Analog Input (Optional Water Reservoir Tank Level Sensor)
 * ==============================================================================
 */

#include <Arduino.h>

// Actuator Pin Definitions
const int PIN_STATUS_LED    = 2;
const int PIN_VALVE_PUMP    = 4;
const int PIN_SPRAY_VALVE   = 5;
const int PIN_BUZZER        = 18;

// Sensor Pin Definitions
const int PIN_SOIL_MOISTURE = 34;
const int PIN_TANK_LEVEL    = 35;

// Set to true only when using an active-LOW relay board. Keeping this explicit
// prevents a wiring change from silently reversing the actuator's safe state.
const bool RELAY_ACTIVE_LOW = false;

// State Variables
bool valvePumpState = false;
bool sprayValveState = false;
String lastDisease = "NONE";
int lastConfidence = 0;
unsigned long lastTelemetryMillis = 0;

void setRelay(int pin, bool enabled) {
  digitalWrite(pin, (enabled ^ RELAY_ACTIVE_LOW) ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);
  delay(500);

  // Initialize Actuators
  pinMode(PIN_STATUS_LED, OUTPUT);
  pinMode(PIN_VALVE_PUMP, OUTPUT);
  pinMode(PIN_SPRAY_VALVE, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_STATUS_LED, LOW);
  setRelay(PIN_VALVE_PUMP, false);
  setRelay(PIN_SPRAY_VALVE, false);
  digitalWrite(PIN_BUZZER, LOW);

  // Welcome Startup Chirp
  tone(PIN_BUZZER, 1800, 100);
  delay(120);
  tone(PIN_BUZZER, 2400, 150);

  Serial.println("{\"status\":\"READY\",\"device\":\"ESP32_SIH_ACTUATOR\",\"version\":\"2.0\",\"baud\":115200}");
}

// Simple JSON Key Extractor Helper
String extractJsonValue(String json, String key) {
  int keyIndex = json.indexOf("\"" + key + "\"");
  if (keyIndex == -1) return "";
  int colonIndex = json.indexOf(":", keyIndex);
  if (colonIndex == -1) return "";
  int startIndex = colonIndex + 1;
  while (startIndex < json.length() && (json[startIndex] == ' ' || json[startIndex] == '\"')) {
    startIndex++;
  }
  int endIndex = startIndex;
  while (endIndex < json.length() && json[endIndex] != '\"' && json[endIndex] != ',' && json[endIndex] != '}') {
    endIndex++;
  }
  return json.substring(startIndex, endIndex);
}

void loop() {
  // 1. Process Incoming Commands from Qualcomm Web Command Center
  if (Serial.available() > 0) {
    String inputLine = Serial.readStringUntil('\n');
    inputLine.trim();

    if (inputLine.length() > 0 && inputLine.startsWith("{")) {
      digitalWrite(PIN_STATUS_LED, HIGH);

      // Extract Actuation Directives
      String disease = extractJsonValue(inputLine, "disease");
      String spray = extractJsonValue(inputLine, "spray_solenoid");
      String pump = extractJsonValue(inputLine, "pump");
      String conf = extractJsonValue(inputLine, "conf");

      if (disease.length() > 0) {
        lastDisease = disease;
      }
      if (conf.length() > 0) {
        lastConfidence = conf.toInt();
      }

      // Only an explicit command may change the spray valve. A classifier label
      // is advisory data and must never be enough to discharge chemicals.
      if (spray == "1" || spray == "0") {
        sprayValveState = (spray == "1");
        setRelay(PIN_SPRAY_VALVE, sprayValveState);
        if (sprayValveState) tone(PIN_BUZZER, 2200, 120);
      }

      // Actuate Irrigation Solenoid Pump
      if (pump == "1") {
        valvePumpState = true;
        setRelay(PIN_VALVE_PUMP, true);
      } else if (pump == "0") {
        valvePumpState = false;
        setRelay(PIN_VALVE_PUMP, false);
      }

      // Acknowledge to Command Center
      Serial.print("{\"ack\":true,\"disease\":\"");
      Serial.print(lastDisease);
      Serial.print("\",\"spray\":");
      Serial.print(sprayValveState ? 1 : 0);
      Serial.print(",\"pump\":");
      Serial.print(valvePumpState ? 1 : 0);
      Serial.println("}");

      delay(30);
      digitalWrite(PIN_STATUS_LED, LOW);
    }
  }

  // 2. Periodic Sensor Telemetry Broadcast to Browser (every 3 seconds)
  if (millis() - lastTelemetryMillis > 3000) {
    lastTelemetryMillis = millis();

    int rawMoisture = analogRead(PIN_SOIL_MOISTURE);
    // Convert 0-4095 ADC to 0-100% moisture estimate
    float moisturePct = constrain(map(rawMoisture, 3200, 1400, 0, 100), 0, 100);

    int rawTank = analogRead(PIN_TANK_LEVEL);
    float tankPct = constrain(map(rawTank, 0, 4095, 0, 100), 0, 100);

    Serial.print("{\"telemetry\":true,\"node\":2,\"moisture\":");
    Serial.print(moisturePct, 1);
    Serial.print(",\"tank\":");
    Serial.print(tankPct, 0);
    Serial.print(",\"spray_valve\":");
    Serial.print(sprayValveState ? 1 : 0);
    Serial.print(",\"pump_valve\":");
    Serial.print(valvePumpState ? 1 : 0);
    Serial.println("}");
  }
}
