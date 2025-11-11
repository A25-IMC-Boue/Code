#ifndef MESSAGE_STRUCT_H
#define MESSAGE_STRUCT_H

#include <Arduino.h>

// Message struct
struct Message {
    char type[5] = "TEMP";
    char message[8] = "River";
    float temperature;
};

// TODO : Add bunch of diffrent message types then add a messsage type element before data is sent so receiver unpacks in function of type
#endif