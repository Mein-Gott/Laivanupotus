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
	oled.begin();
}

void loop()
{
	oled.draw_boat_screen();
}