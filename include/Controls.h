#pragma once
#include "constants.h"
#include "GameLogic.h"

#include <Arduino.h>
#include <vector>




class Controls {
public:
	Controls();
	void setup(const constants::PLAYER_CONTROL_PINS& control_pins);
	void loop();

	bool new_action_available { false };
	int row_knob_value { 0 };
	int column_knob_value { 0 };
	int orientation_knob_value { 0 };

private:
	class Encoder
	{
	public:
		Encoder();
		void setup(const int& clk, const int& dt);

		int encoder_position { 0 };

	private:
		static void encoder_ISR(void* arg);
		void read_encoder();
	
	private:
		int pin_CLK { -1 };
		int pin_DT { -1 };

		int last_CLK;
		int current_CLK;
	};


private:
	int ok_button_pin_DT;
	
	Encoder row_knob;
	Encoder column_knob;
	Encoder orientation_knob;
};