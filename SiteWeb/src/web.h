#ifndef WEB_H
#define WEB_H

#include <Arduino.h>

// Initialize the web interface and start AP
// ssid and password are the softAP credentials
void webBegin(const char* ssid, const char* password);

// Register pointers to the variables that will be displayed on the web page
void webSetDataPointers(float* airPtr, float* eauPtr, float* turbPtr);

// Call from loop to handle incoming clients
void webHandleClient();

#endif // WEB_H
