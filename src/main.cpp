#include <Arduino.h>
#include "GameLogic.h"
#include "OLED.h"

GameLogic gameLogic;
OLED oled;


void setup()
{
	if (constants::RUN_IN_DEBUG_MODE){
		Serial.begin(constants::BAUD_RATE);
	}

	gameLogic = GameLogic();
	oled = OLED();
	oled.setup();
}

void loop()
{
	oled.draw_screens();
}