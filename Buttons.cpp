#include "Buttons.h"

bool Buttons::plusPressed()
{
    if (digitalRead(PIN_PLUS) == LOW) {
        unsigned long now = millis();
        if (now - lastPressPlus > debounceDelay) {
            lastPressPlus = now;
            return true;
        }
    }
    return false;
}

bool Buttons::minusPressed()
{
    if (digitalRead(PIN_MINUS) == LOW) {
        unsigned long now = millis();
        if (now - lastPressMinus > debounceDelay) {
            lastPressMinus = now;
            return true;
        }
    }
    return false;
}

bool Buttons::startPressed()
{
    if (digitalRead(PIN_START) == LOW) {
        unsigned long now = millis();
        if (now - lastPressStart > debounceDelay) {
            lastPressStart = now;
            return true;
        }
    }
    return false;
}

bool Buttons::modePressed()
{
    if (digitalRead(PIN_MODE) == LOW) {
        unsigned long now = millis();
        if (now - lastPressMode > debounceDelay) {
            lastPressMode = now;
            return true;
        }
    }
    return false;
}


