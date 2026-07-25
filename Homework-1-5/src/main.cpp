#include <Arduino.h>

#define EXTERNAL_BUTTON 18

volatile int16_t counter = 0;
volatile bool buttonEventFlag = false;
unsigned long lastDebounceTime = 0;

// Minimal debounce is 40ms
// Мікроконтролер зчитує брязкіт як натиск на кнопку коли кнопка була декілька раз щвидко натиснути
// Середня протяжність брязкітання становить 302 мікросекунд

const unsigned long debounceDelay = 40;

void IRAM_ATTR onClick() {
  buttonEventFlag = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(EXTERNAL_BUTTON, INPUT);
  attachInterrupt(digitalPinToInterrupt(EXTERNAL_BUTTON), onClick, FALLING);
}

void loop() {
  if (buttonEventFlag) {
    buttonEventFlag = false;
    unsigned long now = millis();
    if (now - lastDebounceTime > debounceDelay) {
      counter++;
      lastDebounceTime = now;
    }
  }

  Serial.println("Button pressed count: " + String(counter));
  delay(250);
}