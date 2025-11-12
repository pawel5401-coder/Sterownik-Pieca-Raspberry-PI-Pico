#include "Controler.h"
#include "Relay.h"
#include "Buttons.h"
#include <Arduino.h>
#include <algorithm>

//Controler::Controler() 
//{
	
//}



void Controler::fuel_trim()
{
    if (state.mode == "Boost") {
		state.on_time = 1.00;
		state.off_time = 6.00;
		state.Fcur = 1.70;
    }
    else if (state.mode == "Maintain") {
        if (state.T_target <= state.Tcur) {
			state.on_time = 0.5;
			state.off_time = 7.00;
			state.Fcur = 0.80;
        }
    }
    else {
        state.on_time = 0;
		state.off_time = 0;
		state.Fcur = 0;
    }
}

void Controler::wygaszanie() {
	if (state.shutdown_timer > 0 && !state.shutdown_active && state.system_on) {
		state.shutdown_active = true;
		state.shutdown_start = millis();
	}

	if (state.shutdown_active) {
		unsigned long elapsed = (millis() - state.shutdown_start) / 60000;  // minuty
		int remaining = std::max(0, state.shutdown_timer - (int)elapsed);

		if (remaining <= 0) {
			fuelpump->Off();
			state.system_on = false;
			state.mode = "OFF";
			state.shutdown_active = false;
		}
	}
}


void Controler::tryb()
{
	if (!state.system_on) {
		state.mode = "OFF";
	}
	else {
		unsigned long elapsed = millis() - timefromstart;
		if (state.Tcur < 30 && elapsed < 5400000UL) {
			state.mode = "Boost";
		}
		else {
			if (state.Tcur >= state.T_target) {
				state.mode = "Maintain";
			}
			else if (state.Tcur < state.T_target - state.hysteresis) {
				state.mode = "Boost";
			}
		}
	}
}

void Controler::updateAll() {
	for (auto* r : relay)
		r->update(state);
}

void Controler::handleButtons()
{
	if (przyciski->startPressed()) {
		state.system_on = !state.system_on;
		state.mode = state.system_on ? "Boost" : "OFF";
	}
	if (przyciski->modePressed()) {
		state.mode_state = (state.mode_state + 1) % 2;
	}
	if (state.mode_state == 0) {
		if (przyciski->plusPressed()) {
			state.T_target += 1;
			if (state.T_target > 75) {
				state.T_target = 75;
			}
		}
		if (przyciski->minusPressed()) {
			state.T_target -= 1;
			if (state.T_target < 50) {
				state.T_target = 50;
			}
		}
	}
	if (state.mode_state == 1) {
		if (przyciski->plusPressed()) {
			state.shutdown_timer += 30;
			if (state.shutdown_timer > 600) {
				state.shutdown_timer = 600;
			}
		}
		if (state.shutdown_active) {
			state.shutdown_start -= 30;
		}
		if (przyciski->minusPressed()) {
			state.shutdown_timer -= 30;
			if (state.shutdown_timer < 0) {
				state.shutdown_timer = 0;
			}
		}
		if (state.shutdown_active) {
			state.shutdown_start += 30;
		}
	}
}

void Controler::controler_update()
{
	handleButtons();

	updateAll();

	fuel_trim();

	wygaszanie();

	tryb();

	
}
