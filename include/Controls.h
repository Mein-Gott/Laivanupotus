/*
RobustQuadratic
MIT License

Copyright (c) 2026 Daniel Wagenaar

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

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

	// Returns the looped position value (when cycle_length == 10:	13 -> 4, -2 -> 8)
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