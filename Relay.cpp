#include "Relay.h"
FuelPump::FuelPump(int pin)
			: m_pin(pin), m_state(false)
{
	pinMode(m_pin, OUTPUT);
	digitalWrite(m_pin, HIGH);
}

void FuelPump::On()
{
	digitalWrite(m_pin, LOW);
	m_state = true;
}

void FuelPump::Off()
{
	digitalWrite(m_pin, HIGH);
	m_state = false;
}

bool FuelPump::isOn() const
{
	return m_state;
}

void FuelPump::update(SystemState& state)  {
	unsigned long now = millis();

	if (state.mode == "OFF" || !state.system_on) {
		Off();
	}
	else {
		if (isOn()) {
			if ((now - m_lastSwitch) >= (state.on_time * 1000UL)) {
				Off();
				m_lastSwitch = now;
			}
		}
		else {
			if ((now - m_lastSwitch) >= (state.off_time * 1000UL)) {
				On();
				m_lastSwitch = now;
			}
		}
	}
}


Fan::Fan(int pin)
			: m_pin(pin), m_state(false)
{
	pinMode(m_pin, OUTPUT);
	digitalWrite(m_pin, HIGH);
}

void Fan::On()
{
	digitalWrite(m_pin, LOW);
	m_state = true;
}

void Fan::Off()
{
	digitalWrite(m_pin, HIGH);
	m_state = false;
}

bool Fan::isOn() const
{
	return m_state;
}

void Fan::update(SystemState& state) {
	unsigned long now = millis();

	if ((state.mode == "Boost" || state.mode == "Maintain") && !isOn()) {
		On();
		m_fanOffStart = 0;
	}
	else if (state.mode == "OFF") {
		if (m_fanOffStart == 0) {
			m_fanOffStart = now;
		}
		else if (now - m_fanOffStart >= 600000UL) { // 10 minut
			Off();
			m_fanOffStart = 0;
		}
	}
}

WaterPump::WaterPump(int pin)
			: m_pin(pin), m_state(false)
{
	pinMode(m_pin, OUTPUT);
	digitalWrite(m_pin, HIGH);
}

void WaterPump::On()
{
	digitalWrite(m_pin, LOW);
	m_state = true;
}

void WaterPump::Off()
{
	digitalWrite(m_pin, HIGH);
	m_state = false;
}

bool WaterPump::isOn() const
{
	return m_state;
}

void WaterPump::update(SystemState& state) {

	if (state.Tcur >= 35.0f) {
		Off();
	}
	else if (state.Tcur <= 30.0f) {
		On();
	}
}
