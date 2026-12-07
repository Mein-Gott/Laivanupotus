#include "OLED.h"
#include <Arduino.h>
#include <vector>

#include <SPI.h>
#include <U8g2lib.h>

#include "constants.h"
#include "GameLogic.h"


OLED::OLED()
	: screen(
		U8G2_R0,
		/* reset=*/ U8X8_PIN_NONE,
		/* clock=*/ constants::I2C_SCL_PIN,
		/* data= */ constants::I2C_SDA_PIN
	)
{
}

void OLED::setup()
{
	screen.begin();

	first_player_boat_positions = std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot));
	first_player_shot_positions = std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot));

	second_player_boat_positions = std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot));
	second_player_shot_positions = std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot));
}

void OLED::draw_screens() // std::vector<std::vector<BoardState>> boat_positions
{
	screen.firstPage();
	do {
		// FIRST PLAYER
		// boats
		for (int row = 0; row < constants::ROWS; ++row) {
			for (int column = 0; column < constants::COLUMNS; ++column) {
				if (first_player_boat_positions[row][column] == BoardState::empty_no_shot){
					screen.drawBox(column * 3, row * 3 + 30, 1, 1);

				}
				else if (first_player_boat_positions[row][column] == BoardState::boat_no_shot){
					screen.drawBox(column * 3, row * 3 + 30, 2, 2);
				}
			}
		}
		//shots
		for (int row = 0; row < constants::ROWS; ++row) {
			for (int column = 0; column < constants::COLUMNS; ++column) {
				if (first_player_shot_positions[row][column] == BoardState::empty_no_shot)
				{
					screen.drawBox(column * 3 + 30, row * 3, 1, 1);
				}
				else if (first_player_shot_positions[row][column] == BoardState::empty_shot)
				{
					screen.drawBox(column * 3 + 30, row * 3, 2, 2);
				}
				else if (first_player_shot_positions[row][column] == BoardState::boat_shot)
				{
					continue;
				}
			}
		}



		// SECOND PLAYER
		// boats
		for (int row = 0; row < constants::ROWS; ++row) {
			for (int column = 0; column < constants::COLUMNS; ++column) {
				if (second_player_boat_positions[row][column] == BoardState::empty_no_shot){
					screen.drawBox(column * 3 + 60, row * 3 + 30, 1, 1);

				}
				else if (second_player_boat_positions[row][column] == BoardState::boat_no_shot){
					screen.drawBox(column * 3 + 60, row * 3 + 30, 2, 2);

				}
			}
		}
		//shots
		for (int row = 0; row < constants::ROWS; ++row) {
			for (int column = 0; column < constants::COLUMNS; ++column) {
				if (first_player_shot_positions[row][column] == BoardState::empty_no_shot)
				{
					screen.drawBox(column * 3 + 90, row * 3, 1, 1);
				}
				else if (first_player_shot_positions[row][column] == BoardState::empty_shot)
				{
					screen.drawBox(column * 3 + 90, row * 3, 2, 2);
				}
				else if (first_player_shot_positions[row][column] == BoardState::boat_shot)
				{
					continue;
				}
			}
		}
  	} while ( screen.nextPage() );
  	delay(1000);
}


void OLED::update_boat_screen(const int& player_id, std::vector<std::vector<BoardState>> boat_positions)
{
	if (player_id == 0){
		first_player_boat_positions = boat_positions;
	}
	else {
		second_player_boat_positions = boat_positions;
	}
}

void OLED::update_shot_screen(const int& player_id, std::vector<std::vector<BoardState>> shot_positions)
{
	if (player_id == 0){
		first_player_shot_positions = shot_positions;
	}
	else {
		second_player_shot_positions = shot_positions;
	}
}