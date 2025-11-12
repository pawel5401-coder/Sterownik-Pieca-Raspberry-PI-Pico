#include "Sensors.h"




Temperature::Temperature(int pin)
				: oneWire(pin), sensors(&oneWire)
{
	sensors.begin();
}

float Temperature::getTemperatureC(int index)
{
	sensors.requestTemperatures();
	return sensors.getTempCByIndex(index);
}
