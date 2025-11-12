#pragma once
#include <Arduino.h>
#include "SystemState.h"
class Relay
{
public:
    virtual ~Relay() = default;

	virtual bool isOn() const = 0;

    virtual void On() = 0;

    virtual void Off() = 0;

    virtual void update(SystemState& state) = 0;

};


class FuelPump final :public Relay
{
private:
    const int m_pin; 
    bool m_state;
    unsigned long m_lastSwitch{ 0 };


public:
    FuelPump(int pin);
    
    void On() override;

    void Off() override;

    bool isOn() const override;

    void update(SystemState& state) override;
};


class Fan final :public Relay
{
private:
    const int m_pin;
    bool m_state;
    unsigned long m_fanOffStart{ 0 };

public:

    Fan(int pin);

    void On() override;

    void Off() override;

    bool isOn() const override;

    void update(SystemState& state) override;
};

class WaterPump final :public Relay
{
private:
    const int m_pin;
    bool m_state;
  
public:
    WaterPump(int pin);

    void On() override;

    void Off() override;

    bool isOn() const override;

    void update(SystemState& state) override;
};
