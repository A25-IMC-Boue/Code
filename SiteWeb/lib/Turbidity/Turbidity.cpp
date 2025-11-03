#include "Turbidity.h"

TurbiditySensor::TurbiditySensor(int p) : pin(p) {
  pinMode(pin, INPUT);
}

float TurbiditySensor::getTurbidity() {
  int sensorValue = analogRead(pin);
  float voltage = sensorValue * (3.3 / 4095.0);
  
  // Convert voltage to NTU using calibration curve
  // This is a simplified conversion - you may need to adjust based on your calibration
  float ntu = (-1120.4 * voltage * voltage) + (5742.3 * voltage) - 4352.9;
  
  return ntu;
}