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

	bool new_action_available { false };
	bool new_cursor_position_available { false };
	int row_knob_value { 0 };
	int column_knob_value { 0 };
	int orientation_knob_value { 0 };


private:
	void updateKnobValues();
	int cyclicPosition(const int& position, const int& cycle_length);
	
	static void callback(int32_t position);
	void whenTurned(const int32_t& position);
	static Controls* instance;


private:
	int ok_button_pin_DT;
	
	RobustQuadrature::One<constants::CONTROL_PINS.ROW_BUTTON_CLK, constants::CONTROL_PINS.ROW_BUTTON_DT> row_knob;
	RobustQuadrature::One<constants::CONTROL_PINS.COLUMN_BUTTON_CLK, constants::CONTROL_PINS.COLUMN_BUTTON_DT> column_knob;
	RobustQuadrature::One<constants::CONTROL_PINS.ORIENTATION_BUTTON_CLK, constants::CONTROL_PINS.ORIENTATION_BUTTON_DT> orientation_knob;
};