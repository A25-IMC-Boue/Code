#ifndef TURBIDITY_SENSOR_H
#define TURBIDITY_SENSOR_H

#include <Arduino.h>

class TurbiditySensor {
  int pin;
public:
  TurbiditySensor(int pin);
  float getTurbidity();
};

#endif