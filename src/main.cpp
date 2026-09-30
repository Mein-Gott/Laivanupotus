#include <Arduino.h>
#include "GameLogic.h"
#include <StandardCplusplus.h>


GameLogic gameLogic;


void setup()
{
	if (constants::RUN_IN_DEBUG_MODE){
		Serial.begin(constants::BAUD_RATE);
	}

	gameLogic = GameLogic();
}

void loop()
{
  
}