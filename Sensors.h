#pragma once
#include <OneWire.h>
#include <DallasTemperature.h>
class Sensors
{
public:
    virtual ~Sensors() = default;

    virtual float getTemperatureC(int index = 0) = 0;
};

class Temperature final :public Sensors
{
private:
    OneWire oneWire;
    DallasTemperature sensors;

public:
   Temperature(int pin);
    
    float getTemperatureC(int index = 0) override;
   
};