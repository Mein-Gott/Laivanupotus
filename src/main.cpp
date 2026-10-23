#include <Arduino.h>
#include "GameLogic.h"
#include "OLED.h"
#include "Controls.h"

GameLogic gameLogic;
OLED oled;
Controls controls(18, 19, 21);


void setup()
{
	if (constants::RUN_IN_DEBUG_MODE){
		Serial.begin(constants::BAUD_RATE);
	}

	// oled.setup();

	controls.setup();
}

void loop()
{
	// oled.draw_screens();
	controls.loop();
}