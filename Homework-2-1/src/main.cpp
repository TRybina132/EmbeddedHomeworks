#include <Arduino.h>

#define RED_LED_PIN 17
#define GREEN_LED_PIN 18
#define BLUE_LED_PIN 16

const uint8_t redPinInterval = 200;
const uint8_t greenPinInterval = 500;
const uint8_t bluePinInterval = 1000;

long previousRedMillis = 0;
long previousGreenMillis = 0;
long previousBlueMillis = 0;

void changeLed(uint8_t pin, uint8_t interval, long &lastChange);

void setup()
{
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(BLUE_LED_PIN, OUTPUT);
}

void loop()
{
  long current = millis();

  // Check if specified time interval passed between last LED change and current time
  changeLed(RED_LED_PIN, redPinInterval, previousRedMillis);
  changeLed(GREEN_LED_PIN, greenPinInterval, previousGreenMillis);
  changeLed(BLUE_LED_PIN, bluePinInterval, previousBlueMillis);
}

void changeLed(uint8_t pin, uint8_t interval, long &lastChange)
{
  // Check if specified time interval passed between last LED change and current time
  long current = millis();
  if (current - lastChange >= interval)
  {
    lastChange = current;
    digitalWrite(pin, !digitalRead(pin));
  }
}