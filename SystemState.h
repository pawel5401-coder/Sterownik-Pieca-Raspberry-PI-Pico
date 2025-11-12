#pragma once
#include <Arduino.h>
struct SystemState {
    bool systemOn = false;
    String mode = "OFF";
    float Tcur = 0;
    int T_target = 55;
    int hysteresis = 5;
    int shutdown_timer = 0;
    int shutdown_start = 0;
    bool shutdown_active = false;
    int mode_state = 0;
    unsigned long on_time = 0;
    unsigned long off_time = 0;
    float Fcur = 0;
    bool system_on = false;
    
};

