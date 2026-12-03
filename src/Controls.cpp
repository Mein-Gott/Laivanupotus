#include "Controls.h"
#include "constants.h"
#include "GameLogic.h"

#include <Arduino.h>
#include <vector>



// CONTROLS:

Controls::Controls()
{
}

void Controls::setup(const constants::PLAYER_CONTROL_PINS& control_pins)
{
	ok_button_pin_DT = control_pins.OK_BUTTON_DT;
	pinMode(ok_button_pin_DT, INPUT_PULLUP);
}

void Controls::loop()
{
	if (digitalRead(ok_button_pin_DT) == LOW) {
		new_action_available = true;

		row_knob_value = cyclic_position(row_knob.position(), 10);
		column_knob_value = cyclic_position(column_knob.position(), 10);
		orientation_knob_value = cyclic_position(orientation_knob.position(), 4);

		while (digitalRead(ok_button_pin_DT) == LOW) delay(10);
  	}
}

int Controls::cyclic_position(const int& position, const int& cycle_length)
{
	int true_position { position % cycle_length };

	if (true_position < 0)
	{
		true_position += cycle_length;
	}

	return true_position;
}