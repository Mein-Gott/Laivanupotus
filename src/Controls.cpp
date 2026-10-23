#include "Controls.h"
#include <Arduino.h>
#include <vector>

#include "constants.h"
#include "GameLogic.h"


Controls* Controls::instance = nullptr;

void Controls::setup()
{
	pinMode(pin_CLK, INPUT_PULLUP);
	pinMode(pin_DT, INPUT_PULLUP);
	pinMode(pin_SW, INPUT_PULLUP);

	instance = this;

	attachInterrupt(digitalPinToInterrupt(pin_CLK), Controls::encoderISR, CHANGE);

	last_CLK = digitalRead(pin_CLK);
}


void Controls::encoderISR() {
	if (instance != nullptr) {
		instance->readEncoder();
	}
}

void Controls::readEncoder() {
	current_CLK = digitalRead(pin_CLK);

	if (current_CLK != last_CLK) {
		if (digitalRead(pin_DT) != current_CLK) {
			encoder_position++;
		} else {
			encoder_position--;
		}
	}

	last_CLK = current_CLK;
}

void Controls::loop()
{
	if (encoder_position != last_encoder_position) {
    	last_encoder_position = encoder_position;
	}

	if (digitalRead(pin_SW) == LOW) {
		Serial.println(encoder_position);
		while (digitalRead(pin_SW) == LOW) delay(10);
  	}
}