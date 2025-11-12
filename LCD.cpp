#include "LCD.h"
#include <Wire.h>
#include <algorithm>




void LcdDisplay::init() {
    Wire.setSDA(0);
    Wire.setSCL(1);
    Wire.begin();
    lcd.begin(20, 4);  // inicjalizacja LCD
    lcd.backlight();
}

void LcdDisplay::pokazStatus() {

    SystemState& state = controler.state;

    lcd.clear();

    if (state.mode_state == 1) {
        lcd.setCursor(0, 0);
        lcd.print("USTAW TIMER: ");

        int remaining = state.shutdown_active ? max(0, state.shutdown_timer - (millis() - state.shutdown_start) / 60000) : state.shutdown_timer;
        int hours = remaining / 60;
        int minutes = remaining % 60;

        lcd.setCursor(0, 1);
        lcd.print(hours);
        lcd.print("h ");
        lcd.print(minutes);
        lcd.print("min");
    }
    else {
        lcd.setCursor(0, 0);
        lcd.print("Tcur:");
        lcd.print(state.Tcur, 1);
        lcd.print("C");
        lcd.setCursor(12, 0);
        // lcd.print("|Tin:"); lcd.print(state.Tin, 0); lcd.print("C"); // opcjonalnie

        lcd.setCursor(0, 1);
        lcd.print("Tset:");
        lcd.print(state.T_target);
        lcd.print("C");

        if (millis() - last_toggle >= 2000) {
            last_toggle = millis();
            toggle_state = !toggle_state;
        }

        lcd.setCursor(0, 2);
        if (!toggle_state) {
            lcd.print("Mode:");
            lcd.print(state.mode);
        }
        else {
            lcd.print("Fcur:");
            lcd.print(state.Fcur, 2);
            lcd.print("L/h");
        }

        lcd.setCursor(0, 3);
        if (state.shutdown_timer > 0) {
            int remaining = state.shutdown_active ? max(0, state.shutdown_timer - (millis() - state.shutdown_start) / 60000) : state.shutdown_timer;
            int hours = remaining / 60;
            int minutes = remaining % 60;
            lcd.print("Timer: ");
            lcd.print(hours);
            lcd.print(":");
            lcd.print(minutes);
        }
        // lcd.setCursor(0, 3);
        // if (state.shutdown_timer > 0) {
        //     int remaining = state.shutdown_active ? max(0, state.shutdown_timer - (millis() - state.shutdown_start)/60000) : state.shutdown_timer;
        //     int hours = remaining / 60;
        //     int minutes = remaining % 60;

        //     char buf[6]; // "HH:MM" + null
        //     sprintf(buf, "%02d:%02d", hours, minutes);  // dodaje wiod�ce zera automatycznie
        //     lcd.print("Timer: ");
        //     lcd.print(buf);
        // }

        else {
            lcd.print("Timer: --:--");
        }
    }
}




