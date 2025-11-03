#include "LoRaConfig.h"
#include "pinDef.h"
#include "Temperature.h"
#include "Turbidity.h"

//Instanciate LoRa object
LoRa LoRaModule(LoRa_M0, LoRa_M1, ESP_RX, ESP_TX);

// Sensors objects
TurbiditySensor turbidity(TURBIDITY_PIN);
OneWire dsAir(DS18S20_PIN_AIR);
OneWire dsEau(DS18S20_PIN_EAU);
DS18B20 tempSensorAir(dsAir);
DS18B20 tempSensorEau(dsEau);

Message tempAir;
Message tempWater;

// TODO
float turbidityValue = 0;


void setup() {
    Serial.begin(115200);
    delay(100);

    LoRaModule.setConfigMode();
    LoRaModule.begin();
    LoRaModule.printConfiguration();

    bool configSuccess = LoRaModule.config(0x01, 0x02, 0x30);
    if (configSuccess) {
        Serial.println("LoRa module configured successfully");
    } else {
        Serial.println("Failed to configure LoRa module");
    }
    delay(1000);
    Serial.println("Updated Configuration:");
    LoRaModule.printConfiguration();
    
    Serial.println("Sending normal mode:");
    LoRaModule.setNormalMode();
}

void loop() {
    // Get sensor data
    float tempAirSensorData = tempSensorAir.readTemp();
    float tempWaterSensorData = tempSensorEau.readTemp();
    turbidityValue = turbidity.getTurbidity();

    // Debug print before sending
    Serial.print("Sending Air Temp: ");
    Serial.println(tempAirSensorData);
    Serial.print("Sending Water Temp: ");
    Serial.println(tempWaterSensorData);
    Serial.println();
    // Copy float values into byte arrays
    tempAir.temperature = tempAirSensorData;

    Serial.print("air temp in struct: ");
    Serial.println(tempAir.temperature);

    // Send message struct
    LoRaModule.sendBroadcastMessage(tempAir);
    //LoRaModule.sendBroadcastMessage("Hello from transmitter");
    delay(2000);

}