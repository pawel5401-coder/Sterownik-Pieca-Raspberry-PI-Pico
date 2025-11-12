#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include "SystemState.h"
#include "Controler.h"

class LcdDisplay {
private:
    Controler& controler;
    hd44780_I2Cexp lcd;
    unsigned long last_toggle = 0;
    bool toggle_state = false;

public:
    
    LcdDisplay(Controler& ctrl)
        : lcd(0x27, 20, 4), controler(ctrl) {
    }

    void init();

    void pokazStatus();
       
        
};
