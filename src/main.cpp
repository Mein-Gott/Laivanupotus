#include <Arduino.h>
#include "GameLogic.h"
#include "OLED.h"
#include "Controls.h"

GameLogic gameLogic;
OLED oled;
Controls player_1_controls;

int player_in_turn { 0 };

void setup()
{
	if (constants::RUN_IN_DEBUG_MODE){
		Serial.begin(constants::BAUD_RATE);
	}

	oled.setup();

	player_1_controls.setup(constants::PLAYER_1_CONTROL_PINS);
}

void loop()
{
	oled.draw_screens();
	player_1_controls.loop();

	if (player_1_controls.new_action_available){
		gameLogic.continue_game(Action{
			player_in_turn,
			player_1_controls.row_knob_value,
			player_1_controls.column_knob_value,
			player_1_controls.orientation_knob_value
		});


		oled.update_boat_screen(player_in_turn, gameLogic.getBoatPositions(player_in_turn));
		oled.update_shot_screen(player_in_turn, gameLogic.getShotPositions(player_in_turn));


		player_1_controls.new_action_available = false;
		if (player_in_turn == 0){
			player_in_turn = 1;
		} else {
			player_in_turn = 0;
		}
	}
}