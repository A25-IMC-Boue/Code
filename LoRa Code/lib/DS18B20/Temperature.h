#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include <Arduino.h>
#include <OneWire.h>

class DS18B20 {
private:
    OneWire& bus;
    float lastTemp;
    bool lastReadSuccess;

public:
    DS18B20(OneWire& oneWireBus);
    
    // Read temperature from the sensor
    float readTemp();
    
    // Check if last read was successful
    bool isLastReadSuccessful() const { return lastReadSuccess; }
    
    // Get last temperature without reading sensor
    float getLastTemp() const { return lastTemp; }
    
    // Error value returned when read fails
    static constexpr float ERROR_TEMP = -1000.0f;
};

#endif // TEMPERATURE_H