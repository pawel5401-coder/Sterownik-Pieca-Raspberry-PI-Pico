#pragma once
#include <Arduino.h>

class Buttons {
private:
    const int PIN_PLUS;
    const int PIN_MINUS;
    const int PIN_START;
    const int PIN_MODE;
    // Debounce
    unsigned long lastPressPlus = 0;
    unsigned long lastPressMinus = 0;
    unsigned long lastPressStart = 0;
    unsigned long lastPressMode = 0;
    const unsigned long debounceDelay = 50;  // w ms
public:
    Buttons()
        : PIN_PLUS(4), PIN_MINUS(5), PIN_START(2), PIN_MODE(3),
        lastPressPlus(-debounceDelay), lastPressMinus(-debounceDelay),
        lastPressStart(-debounceDelay), lastPressMode(-debounceDelay) {
        pinMode(PIN_PLUS, INPUT_PULLUP);
        pinMode(PIN_MINUS, INPUT_PULLUP);
        pinMode(PIN_START, INPUT_PULLUP);
        pinMode(PIN_MODE, INPUT_PULLUP);
    }

    bool plusPressed();

    bool minusPressed();

    bool startPressed();

    bool modePressed();
};

