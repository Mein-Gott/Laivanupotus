#pragma once
#include "constants.h"
#include "GameLogic.h"
#include <RobustQuadrature.h>

#include <Arduino.h>
#include <vector>




class Controls {
public:
	Controls();
	void setup(const constants::PLAYER_CONTROL_PINS& control_pins);
	void loop();
	int cyclic_position(const int& position, const int& cycle_length);

	bool new_action_available { false };
	int row_knob_value { 0 };
	int column_knob_value { 0 };
	int orientation_knob_value { 0 };


private:
	int ok_button_pin_DT;
	
	RobustQuadrature::One<constants::CONTROL_PINS.ROW_BUTTON_CLK, constants::CONTROL_PINS.ROW_BUTTON_DT> row_knob;
	RobustQuadrature::One<constants::CONTROL_PINS.COLUMN_BUTTON_CLK, constants::CONTROL_PINS.COLUMN_BUTTON_DT> column_knob;
	RobustQuadrature::One<constants::CONTROL_PINS.ORIENTATION_BUTTON_CLK, constants::CONTROL_PINS.ORIENTATION_BUTTON_DT> orientation_knob;
};