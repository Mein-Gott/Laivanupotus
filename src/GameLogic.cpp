#include "GameLogic.h"
#include "constants.h"

#include <Arduino.h>
#include <vector>



// GameLogic class

GameLogic::GameLogic()
{
    players.push_back(Player{
		std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot)),
		std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot)),
		constants::BOAT_AREA
	});
	players.push_back(Player{
		std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot)),
		std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot)),
		constants::BOAT_AREA
	});
}

void GameLogic::continue_game(const Action& action)
{
	if (isValidAction(action) == false){
		return;
	}

	
	if (gameState == GameState::place_boats){
		placeBoat(action);
	}
	else if (gameState == GameState::make_strikes){
		makeStrike(action);
	}
}

void GameLogic::placeBoat(const Action& action)
{
	if (isValidForShipPlacement(action) == false){
		return;
	}
	

	const int boat_length{ constants::BOAT_LENGTHS[boat_length_indices[action.player_id]] };

	for (int i = 0; i < boat_length; ++i)
	{
		const int true_row_index{ RelativeIndex::getRowIndex(action.row_knob_value, i, action.orientation_knob_value) };
		const int true_column_index{ RelativeIndex::getColumnIndex(action.column_knob_value, i, action.orientation_knob_value) };

		players[action.player_id].boat_positions[true_row_index][true_column_index] = BoardState::boat_no_shot;
	}

	afterBoatPlacement(action.player_id);
}

void GameLogic::afterBoatPlacement(const int& player_id)
{
	boat_length_indices[player_id] += 1;

	if (boat_length_indices[0] >= constants::NUMBER_OF_BOATS && boat_length_indices[1] >= constants::NUMBER_OF_BOATS){
		gameState = GameState::make_strikes;
	}
}


void GameLogic::makeStrike(const Action& action)
{
	const int striker{ action.player_id };
	const int victim{ oppositeId(action.player_id) };

	// Decline strike if player has already shot there
	if (players[striker].shot_positions[action.row_knob_value][action.column_knob_value] != BoardState::empty_no_shot){
		return;
	}
	

	if (players[victim].boat_positions[action.row_knob_value][action.column_knob_value] == BoardState::empty_no_shot)
	{
		players[striker].shot_positions[action.row_knob_value][action.column_knob_value] = BoardState::empty_shot;
		players[victim].boat_positions[action.row_knob_value][action.column_knob_value] = BoardState::empty_shot;
		return switchTurn();
	}

	if (players[victim].boat_positions[action.row_knob_value][action.column_knob_value] == BoardState::boat_no_shot)
	{
		players[striker].shot_positions[action.row_knob_value][action.column_knob_value] = BoardState::boat_shot;
		players[victim].boat_positions[action.row_knob_value][action.column_knob_value] = BoardState::boat_shot;
		players[victim].boat_area_left -= 1;
		
		if (players[victim].boat_area_left == 0){
			return endGame(striker);
		}

		// Don't switch turn after a successful strike
	}
}



void GameLogic::endGame(const int& winner_player_id)
{

}

int GameLogic::oppositeId(const int& player_id)
{
	if (!isValidPlayerId(player_id)){
		return -1;
	}


	if (player_id == 0){
		return 1;
	}
	else if (player_id == 1){
		return 0;
	}

	return -1;
}

int RelativeIndex::getRowIndex(const int& row, const int& increment, const int& direction)
{
	int true_row_index{ row };

	if (direction == 0){
		true_row_index -= increment;
	}
	else if (direction == 2){
		true_row_index += increment;
	}

	if (true_row_index < 0 || true_row_index >= constants::ROWS){
		return -1;
	}

	return true_row_index;
}
int RelativeIndex::getColumnIndex(const int& column, const int& increment, const int& direction)
{
	int true_column_index{ column };

	if (direction == 1){
		true_column_index += increment;
	}
	else if (direction == 3){
		true_column_index -= increment;
	}

	if (true_column_index < 0 || true_column_index >= constants::COLUMNS){
		return -1;
	}

	return true_column_index;
}


std::vector<std::vector<BoardState>> GameLogic::getBoatPositions(const int& player_id)
{
	if (!isValidPlayerId(player_id)){
		return std::vector<std::vector<BoardState>>(1, std::vector<BoardState>(1, BoardState::invalid));
	}

	return players[player_id].boat_positions;
}

std::vector<std::vector<BoardState>> GameLogic::getShotPositions(const int& player_id)
{
	if (!isValidPlayerId(player_id)){
		return std::vector<std::vector<BoardState>>(1, std::vector<BoardState>(1, BoardState::invalid));
	}

	return players[player_id].shot_positions;
}


GameState& GameLogic::getGameState()
{
	return gameState;
}



bool GameLogic::isValidPlayerId(const int& player_id)
{
	if (player_id < 0 || player_id > 1){
		if (constants::RUN_IN_DEBUG_MODE){
			Serial.print("'player_id'-variable is out of bounds (doesn't have a value of 0 or 1)");
		}

		return false;
	}

	return true;
}

bool GameLogic::isValidAction(const Action& action)
{
	if (gameState == GameState::make_strikes && action.player_id != player_in_turn){
		return false;
	}
	if (action.row_knob_value < 0 || action.row_knob_value >= constants::ROWS){
		return false;
	}
	if (action.column_knob_value < 0 || action.column_knob_value >= constants::COLUMNS){
		return false;
	}
	if (action.orientation_knob_value < 0 || action.orientation_knob_value >= 4){
		return false;
	}

	return true;
}

bool GameLogic::isValidForShipPlacement(const Action& action)
{
	const int boat_length{ constants::BOAT_LENGTHS[boat_length_indices[action.player_id]] };

	for (int i = 0; i < boat_length; ++i)
	{
		int true_row_index{ RelativeIndex::getRowIndex(action.row_knob_value, i, action.orientation_knob_value) };
		int true_column_index{ RelativeIndex::getColumnIndex(action.column_knob_value, i, action.orientation_knob_value) };

		if (true_row_index == -1 || true_column_index == -1){
			return false;
		}
		if (players[action.player_id].boat_positions[true_row_index][true_column_index] == BoardState::boat_no_shot){
			return false;
		}
	}

	return true;
}

void GameLogic::switchTurn()
{
	if (player_in_turn < 0 || player_in_turn > 1){
		if (constants::RUN_IN_DEBUG_MODE){
			Serial.print("switchTurn: 'player_in_turn'-variable is out of bounds (doesn't have a value of 0 or 1)");
		}
	}

	if (player_in_turn == 0) {
		player_in_turn = 1;
	}
	else if (player_in_turn == 1) {
		player_in_turn = 0;
	}
}