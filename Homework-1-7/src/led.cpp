#include "Led.h"
#include <Arduino.h>

void Led::init() {
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
    _state = LedState::OFF;
}

void Led::set(LedState state) {
    bool isOn = (state == LedState::ON);
    digitalWrite(_pin, isOn ? HIGH : LOW);
    _state = state;
    _lastChangeTime = millis();
}

void Led::update() {
     unsigned long currentTime = millis();
     if (currentTime - _lastChangeTime >= _interval) {
        set(_state == LedState::ON ? LedState::OFF : LedState::ON);
    }
}