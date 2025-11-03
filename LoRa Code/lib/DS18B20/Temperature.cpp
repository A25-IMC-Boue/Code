#include "Temperature.h"

DS18B20::DS18B20(OneWire& oneWireBus) 
    : bus(oneWireBus)
    , lastTemp(ERROR_TEMP)
    , lastReadSuccess(false)
{
}

float DS18B20::readTemp() {
    byte data[9];
    byte addr[8];

    bus.reset_search();
    if (!bus.search(addr)) {
        lastReadSuccess = false;
        lastTemp = ERROR_TEMP;
        return ERROR_TEMP;
    }

    if (OneWire::crc8(addr, 7) != addr[7]) {
        Serial.println("CRC invalid on bus");
        lastReadSuccess = false;
        lastTemp = ERROR_TEMP;
        return ERROR_TEMP;
    }

    if (addr[0] != 0x10 && addr[0] != 0x28) {
        Serial.print("Device not recognized, family=0x");
        Serial.println(addr[0], HEX);
        lastReadSuccess = false;
        lastTemp = ERROR_TEMP;
        return ERROR_TEMP;
    }

    bus.reset();
    bus.select(addr);
    bus.write(0x44, 1);

    delay(750);  // Wait for conversion

    bus.reset();
    bus.select(addr);
    bus.write(0xBE);

    for (int i = 0; i < 9; i++) {
        data[i] = bus.read();
    }

    int16_t raw = (data[1] << 8) | data[0];
    lastTemp = (float)raw / 16.0;
    lastReadSuccess = true;
    return lastTemp;
}