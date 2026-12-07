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

    void update_boat_screen(std::vector<std::vector<BoardState>> boats);
    void update_shot_screen(std::vector<std::vector<BoardState>> shots);
    void update_game_state(GameState& state);

    void update_cursor(const int& row_index, const int& column_index, const int& orientation);

    
private:
    int get_pixel_index(const int& screen_index, const int& row_index, const int& column_index);

    int get_true_row_index(const int& screen_index, const int& row_index, const int& column_index);
    int get_true_column_index(const int& screen_index, const int& row_index, const int& column_index);

    int get_orientation(const int& screen_index);


    uint32_t get_32_bit_color(const constants::RGB& color);
    void set_to_corresponding_color(const int& screen_index, const int& game_row_index, const int& game_column_index, const BoardState& board_state);
    void revert_previous_cursor_location(const int& row_index, const int& column_index, const int& orientation);
    void revert_previous_cue_location(const int& row_index, const int& column_index, const int& orientation);
    void update_previous_cursor_positions(const int& row_index, const int& column_index, const int& orientation);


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