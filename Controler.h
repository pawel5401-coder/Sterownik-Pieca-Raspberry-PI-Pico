#pragma once
#include <memory>
#include <vector>
#include "SystemState.h"
#include "Buttons.h"
#include "Relay.h"



class Controler
{
private:
	
	std::unique_ptr<Buttons> przyciski;
	std::unique_ptr<FuelPump> fuelpump;
	std::unique_ptr<Fan> fan;
	std::unique_ptr<WaterPump> waterpump;
	std::vector<Relay*> relay;
	unsigned long timefromstart{ 0 };

public:
SystemState state;
	Controler()
		:przyciski(std::make_unique<Buttons>()), waterpump(std::make_unique<WaterPump>(19)),
		fuelpump(std::make_unique<FuelPump>(18)),
		fan(std::make_unique<Fan>(20))
	{
		relay.push_back(waterpump.get());
		relay.push_back(fan.get());
		relay.push_back(fuelpump.get());
	}

	void handleButtons();

	void fuel_trim();

	void wygaszanie();

	void tryb();

	void updateAll();

	void controler_update();

};

