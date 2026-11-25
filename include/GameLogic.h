#pragma once
#include "constants.h"

#include <Arduino.h>
#include <vector>
#include <cstdint>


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

enum class BoatState
{
	empty_no_shot,
	empty_shot,
	boat_no_shot,
	boat_shot,
	boat_shipwreck,
	invalid
};

enum class ShotState
{
	empty_no_shot,
	empty_shot,
	boat_shot,
	boat_shipwreck,
	invalid
};


struct Boards
{
	std::vector<std::vector<BoatState>> boat_positions;
	std::vector<std::vector<ShotState>> shot_positions;

	Boards(
		std::vector<std::vector<BoatState>> boats = std::vector<std::vector<BoatState>>(constants::ROWS, std::vector<BoatState>(constants::COLUMNS, BoatState::empty_no_shot)),
		std::vector<std::vector<ShotState>> shots = std::vector<std::vector<ShotState>>(constants::ROWS, std::vector<ShotState>(constants::COLUMNS, ShotState::empty_no_shot))
	)
		: boat_positions(boats),
		shot_positions(shots)
	{
	}
};



class GameLogic {
public:
	GameLogic();

    void continue_game(const Action& action);

	std::vector<std::vector<BoatState>> getBoatPositions(const int& player_id); // 0 == first player, 1 == second player
	std::vector<std::vector<ShotState>> getShotPositions(const int& player_id); // 0 == first player, 1 == second player
	
	
private:
    void placeBoat(const Action& action);
    void makeStrike(const Action& action);
	void switchTurn();
	void switchToMakingShots();
	void endGame(const int& winner_player_id);

	bool isValidAction(const Action& action);
	bool isValidPlayerId(const int& player_id);
	bool isValidForShipPlacement(const Action& action);
	int oppositeId(const int& player_id);
	int getRowIndex(const int& row, const int& increment, const int& direction); // Returns -1 if true coordinate is out of bounds
	int getColumnIndex(const int& column, const int& increment, const int& direction); // Returns -1 if true coordinate is out of bounds

	enum class GameState
	{
		place_boats,
		make_strikes,
	};
	GameState gameState;
	
	struct Player
	{
		std::vector<std::vector<BoatState>> boat_positions;

		std::vector<std::vector<ShotState>> shot_positions;

		int boat_area_left;
	};

private:
    int player_in_turn; // 0 or 1, 0 acts first
	int current_boat_length_index; // Running index for array "constants::BOAT_LENGTHS"

	std::vector<Player> players;
};