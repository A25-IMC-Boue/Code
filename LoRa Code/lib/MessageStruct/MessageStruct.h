#ifndef MESSAGE_STRUCT_H
#define MESSAGE_STRUCT_H

// Dependencies
#include <Arduino.h>

// Message struct
struct Message {
    float AirTemperature;
    float WaterTemperature;
    
};

// TODO : Add bunch of diffrent message types then add a messsage type element before data is sent so receiver unpacks in function of type
#endif