#pragma once
#include "constants.h"

#include <Arduino.h>
#include <vector>
#include <cstdint>

namespace RelativeIndex
{
	int getRowIndex(const int& row, const int& increment, const int& direction); // Returns -1 if true coordinate is out of bounds
	int getColumnIndex(const int& column, const int& increment, const int& direction); // Returns -1 if true coordinate is out of bounds
}


struct Action
{
	int player_id{ 0 }; // 0 == first player, 1 == second player
	int row_knob_value{ 0 }; // 0 - 9
	int column_knob_value{ 0 }; // 0 - 9
	int orientation_knob_value{ 0 }; // 0 - 4

	Action(int player = 0, int row = 0, int column = 0, int orientation = 0)
    	: player_id(player),
        row_knob_value(row),
        column_knob_value(column),
        orientation_knob_value(orientation)
    {
    }
};

enum class BoardState
{
	empty_no_shot,
	empty_shot,
	boat_no_shot,
	boat_shot,
	boat_shipwreck,
	cursor,
	orientation_cue,
	invalid
};

enum class GameState
{
	place_boats,
	make_strikes,
	game_ends
};

struct Boards
{
	std::vector<std::vector<BoardState>> boat_positions;
	std::vector<std::vector<BoardState>> shot_positions;
	GameState game_state;

	Boards(
		std::vector<std::vector<BoardState>> boats = std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot)),
		std::vector<std::vector<BoardState>> shots = std::vector<std::vector<BoardState>>(constants::ROWS, std::vector<BoardState>(constants::COLUMNS, BoardState::empty_no_shot)),
		GameState state = GameState::place_boats
	)
		: boat_positions(boats),
		shot_positions(shots),
		game_state(state)
	{
	}
};



class GameLogic {
public:
	GameLogic();

    void continue_game(const Action& action);

	std::vector<std::vector<BoardState>> getBoatPositions(const int& player_id); // 0 == first player, 1 == second player
	std::vector<std::vector<BoardState>> getShotPositions(const int& player_id); // 0 == first player, 1 == second player
	
	GameState& getGameState();

	
	
private:
    void placeBoat(const Action& action);
	void afterBoatPlacement(const int& player_id);
    void makeStrike(const Action& action);
	void switchTurn();
	void endGame(const int& winner_player_id);

	bool isValidAction(const Action& action);
	bool isValidPlayerId(const int& player_id);
	bool isValidForShipPlacement(const Action& action);
	int oppositeId(const int& player_id);
	
	
	struct Player
	{
		std::vector<std::vector<BoardState>> boat_positions;
		std::vector<std::vector<BoardState>> shot_positions;
		
		int boat_area_left;
	};
	
private:
	GameState gameState { GameState::place_boats };
    int player_in_turn { 0 }; // Relevant when making strikes. Has a value of '0' or '1'. Main player ('0') acts first.
	int boat_length_indices[2] = { 0, 0 }; // Players' running indices for array "constants::BOAT_LENGTHS". Keeps track of which boats have been placed
	
	std::vector<Player> players;
};