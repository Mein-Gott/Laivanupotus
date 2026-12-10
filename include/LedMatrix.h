#pragma once
#include "constants.h"
#include "GameLogic.h"

#include <Adafruit_NeoPixel.h>

#include <Arduino.h>
#include <vector>



class LedMatrix {
public:
    LedMatrix();
    void setup();

    void updateBoatScreen(std::vector<std::vector<BoardState>> boats);
    void updateShotScreen(std::vector<std::vector<BoardState>> shots);
    void updateGameState(const GameState& state);

    void updateCursor(const int& row_index, const int& column_index, const int& orientation);

    
private:
    int getPixelIndex(const int& screen_index, const int& row_index, const int& column_index);

    int getTrueRowIndex(const int& screen_index, const int& row_index, const int& column_index);
    int getTrueColumnIndex(const int& screen_index, const int& row_index, const int& column_index);

    int getOrientation(const int& screen_index);


    uint32_t get32BitColor(const constants::RGB& color);
    void setToCorrespondingColor(const int& screen_index, const int& game_row_index, const int& game_column_index, const BoardState& board_state);
    void revertPreviousCursorLocation(const int& row_index, const int& column_index, const int& orientation);
    void revertPreviousCueLocation(const int& row_index, const int& column_index, const int& orientation);
    void updatePreviousCursorPositions(const int& row_index, const int& column_index, const int& orientation);


private: 
    Adafruit_NeoPixel pixels;

    std::vector<std::vector<BoardState>> boat_positions;
    std::vector<std::vector<BoardState>> shot_positions;
    GameState game_state;

    int previous_cursor_row_index { 0 };
    int previous_cursor_column_index { 0 };
    int previous_cursor_orientation { 0 };
    int previous_screen_index { 0 };
};