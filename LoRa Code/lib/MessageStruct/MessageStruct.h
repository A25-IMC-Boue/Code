#ifndef MESSAGE_STRUCT_H

#include <Arduino.h>

// Message struct
struct Message {
    char type[5] = "TEMP";
    char message[8] = "River";
    float temperature;
};

#endif