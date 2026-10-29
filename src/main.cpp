#include <Arduino.h>
#include "GameLogic.h"
#include "OLED.h"
#include "Controls.h"

GameLogic gameLogic;
OLED oled;
Controls player_1_controls;


void setup()
{
	if (constants::RUN_IN_DEBUG_MODE){
		Serial.begin(constants::BAUD_RATE);
	}

	// oled.setup();

	player_1_controls.setup(constants::PLAYER_1_CONTROL_PINS);
}

void loop()
{
	// oled.draw_screens();
	player_1_controls.loop();
}