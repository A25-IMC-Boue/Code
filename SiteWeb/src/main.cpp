#include <Arduino.h>
#include "web.h"
#include "Turbidity.h"
#include <OneWire.h>
#include "DS18B20.h"
#include <ESPmDNS.h>

// Pins definition
#define TURBIDITY_PIN 9
#define DS18S20_PIN_AIR 4
#define DS18S20_PIN_EAU 7

// WiFi credentials
#define WIFI_SSID "IMC_Buoy"
#define WIFI_PASSWORD "123456789"

// Sensor objects
TurbiditySensor turbidity(TURBIDITY_PIN);
OneWire dsAir(DS18S20_PIN_AIR);
OneWire dsEau(DS18S20_PIN_EAU);
DS18B20 tempSensorAir(dsAir);
DS18B20 tempSensorEau(dsEau);

float tempAir = 0;
float tempEau = 0;
float turbidityValue = 0;



void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("--- IMC Buoy boot ---");

  webSetDataPointers(&tempAir, &tempEau, &turbidityValue);
  webBegin(WIFI_SSID, WIFI_PASSWORD);
}

void readSensors() {
  // Read all sensors and update global variables
  tempAir = tempSensorAir.readTemp();
  tempEau = tempSensorEau.readTemp();
  turbidityValue = turbidity.getTurbidity();
}

void loop() {
  readSensors();

  webHandleClient();
  
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 2000) {
    lastPrint = millis();
    Serial.print("Air Temp: ");
    Serial.print(tempAir);
    Serial.print(" C, Water Temp: ");
    Serial.print(tempEau);
    Serial.print(" C, Turbidity: ");
    Serial.print(turbidityValue);
    Serial.println(" NTU");
  }
  delay(10);
}

