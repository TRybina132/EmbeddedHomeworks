#include <Arduino.h>

#define LED_RED 13
#define LED_BLUE 16
#define EXTERNAL_BUTTON 18
#define INTERNAL_BUTTON 0

unsigned const long debounceDelay = 50;
unsigned long lastDebounceTime = 0;

int lastExButtonState = LOW;
int lastInButtonState = HIGH;
int redLedState = LOW;
int blueLedState = LOW;

long const slowModeDelay = 5000;
long const fastModeDelay = 1000;

long ledModeDelay = -1;

void setup() {
  Serial.begin(115200);

  pinMode(EXTERNAL_BUTTON, INPUT);
  pinMode(INTERNAL_BUTTON, INPUT_PULLUP);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
}




void loop() {
  int inButtonState = digitalRead(INTERNAL_BUTTON);
  int exButtonState = digitalRead(EXTERNAL_BUTTON);

  if(millis() - lastDebounceTime > debounceDelay && 
  ((inButtonState != lastInButtonState) || (exButtonState != lastExButtonState)) ) 
  {
    lastDebounceTime = millis();

    lastInButtonState = inButtonState;
    lastExButtonState = exButtonState;

    if(inButtonState == LOW) {
      ledModeDelay = slowModeDelay;
      Serial.println("Slow mode ON");
    } else if(exButtonState == HIGH) {
      ledModeDelay = fastModeDelay;
      Serial.println("FAST MODE ON");
    }
  }

  if(ledModeDelay != -1) {
    digitalWrite(LED_BLUE, LOW);
    digitalWrite(LED_RED, HIGH);
    delay(ledModeDelay);
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_BLUE, HIGH);
    delay(ledModeDelay);
  }


  delay(debounceDelay);
}