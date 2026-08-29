#include <Arduino.h>
#include "led.h"
#include "ledConfig.cpp"

Led led(LedConfig::LedPin, LedConfig::intervalMs);

void setup() {
  led.init(); 
}

void loop() {
  led.update();
}