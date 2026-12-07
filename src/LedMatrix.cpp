#include "LedMatrix.h"
#include "constants.h"
#include "GameLogic.h"

#include <Adafruit_NeoPixel.h>

#include <Arduino.h>
#include <vector>



LedMatrix::LedMatrix()
    : pixels(
		constants::LED_SETTINGS.PLAYER_LED_PIXEL_COUNT,
		constants::LED_SETTINGS.LED_PIN,
		NEO_GRB + NEO_KHZ800
	)
{
}

void LedMatrix::setup()
{
    #if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
	clock_prescale_set(clock_div_1);
	#endif

	pixels.begin();
    pixels.clear();
    pixels.setBrightness(constants::LED_SETTINGS.BRIGHTNESS);

    game_state = GameState::place_boats;
}



void LedMatrix::update_boat_screen(std::vector<std::vector<BoardState>> boats)
{
    boat_positions = boats; // Save updated values to let cursor change values safely

    for (int game_row = 0; game_row < constants::ROWS; ++game_row)
    {
        for (int game_column = 0; game_column < constants::COLUMNS; ++game_column)
        {
            set_to_corresponding_color(0, game_row, game_column, boat_positions[game_row][game_column]);
        }
    }

    pixels.show();
}

void LedMatrix::update_shot_screen(std::vector<std::vector<BoardState>> shots)
{
    shot_positions = shots;

    for (int game_row = 0; game_row < constants::ROWS; ++game_row)
    {
        for (int game_column = 0; game_column < constants::COLUMNS; ++game_column)
        {
            set_to_corresponding_color(1, game_row, game_column, shot_positions[game_row][game_column]);
        }
    }

    pixels.show();
}


void LedMatrix::update_game_state(GameState& state)
{
    if (state != game_state)
    {
        update_cursor(previous_cursor_row_index, previous_cursor_column_index, previous_cursor_orientation);
        game_state = state;
    }
}


void LedMatrix::update_cursor(const int& row_index, const int& column_index, const int& orientation)
{
    int current_board_index { 0 };

    if (game_state == GameState::place_boats) {
        current_board_index = 0;
    } else {
        current_board_index = 1;
    }


    // Revert old cursor and cue
    revert_previous_cursor_location(row_index, column_index, orientation);
    revert_previous_cue_location(row_index, column_index, orientation);

    // Light new cursor position
    set_to_corresponding_color(current_board_index, row_index, column_index, BoardState::cursor);

    // Light new orientation cue
    if (game_state == GameState::place_boats)
    {
        const int cue_row_index { RelativeIndex::getRowIndex(row_index, 1, orientation) };
        const int cue_column_index { RelativeIndex::getColumnIndex(column_index, 1, orientation) };

        if (cue_row_index != -1 && cue_column_index != -1){  // Show only if cue is in bounds
            set_to_corresponding_color(0, cue_row_index, cue_column_index, BoardState::orientation_cue);
        }
    }

    update_previous_cursor_positions(row_index, column_index, orientation);
    pixels.show();
}

void LedMatrix::revert_previous_cursor_location(const int& row_index, const int& column_index, const int& orientation)
{
    std::vector<std::vector<BoardState>> previous_board_matrix;

    if (previous_screen_index == 0){
        previous_board_matrix = boat_positions;
    } else {
        previous_board_matrix = shot_positions;
    }


    set_to_corresponding_color(previous_screen_index,
        previous_cursor_row_index,
        previous_cursor_column_index,
        previous_board_matrix[previous_cursor_row_index][previous_cursor_column_index]
    );
}

void LedMatrix::revert_previous_cue_location(const int& row_index, const int& column_index, const int& orientation)
{
    std::vector<std::vector<BoardState>> previous_board_matrix;

    if (previous_screen_index == 0){
        previous_board_matrix = boat_positions;
    } else {
        previous_board_matrix = shot_positions;
    }


    if (previous_screen_index == 1) { // Skip if there is no previous cue
        return;
    }

    const int previous_cue_row_index { RelativeIndex::getRowIndex(previous_cursor_row_index, 1, previous_cursor_orientation) };
    const int previous_cue_column_index { RelativeIndex::getColumnIndex(previous_cursor_column_index, 1, previous_cursor_orientation) };

    if (previous_cue_row_index != -1 && previous_cue_column_index != -1) {  // Revert only if previous cue was in bounds
        set_to_corresponding_color(0,
            previous_cue_row_index,
            previous_cue_column_index,
            boat_positions[previous_cue_row_index][previous_cue_column_index]
        );
    }
}

void LedMatrix::update_previous_cursor_positions(const int& row_index, const int& column_index, const int& orientation)
{
    previous_cursor_row_index = row_index;
    previous_cursor_column_index = column_index;
    previous_cursor_orientation = orientation;

    if (game_state == GameState::place_boats) {
        previous_screen_index = 0;
    }
    else {
        previous_screen_index = 1;
    }
}



void LedMatrix::set_to_corresponding_color(const int& screen_index, const int& game_row_index, const int& game_column_index, const BoardState& board_state)
{
    const int offset_row {game_row_index + constants::LED_SETTINGS.TOP_OFFSET};
    const int offset_column {game_column_index + constants::LED_SETTINGS.LEFT_OFFSET};

    uint32_t color_32_bit;

    if (board_state == BoardState::empty_no_shot)
    {
        color_32_bit = get_32_bit_color(constants::COLORS::EMPTY_NO_SHOT);
    }
    else if (board_state == BoardState::empty_shot)
    {
        color_32_bit = get_32_bit_color(constants::COLORS::EMPTY_SHOT);
    }
    else if (board_state == BoardState::boat_no_shot)
    {
        color_32_bit = get_32_bit_color(constants::COLORS::BOAT_NO_SHOT);
    }
    else if (board_state == BoardState::boat_shot)
    {
        color_32_bit = get_32_bit_color(constants::COLORS::BOAT_SHOT);
    }
    else if (board_state == BoardState::boat_shipwreck)
    {
        color_32_bit = get_32_bit_color(constants::COLORS::BOAT_SHIPWRECK);
    }
    else if (board_state == BoardState::cursor)
    {
        color_32_bit = get_32_bit_color(constants::COLORS::CURSOR);
    }
    else if (board_state == BoardState::orientation_cue)
    {
        color_32_bit = get_32_bit_color(constants::COLORS::ORIENTATION_CUE);
    }

    pixels.setPixelColor(get_pixel_index(screen_index, offset_row, offset_column), color_32_bit);
}


int LedMatrix::get_pixel_index(const int& screen_index, const int& row_index, const int& column_index)
{
    int true_row_index { get_true_row_index(screen_index, row_index, column_index) };
    int true_column_index  { get_true_column_index(screen_index, row_index, column_index) };


    if (true_column_index % 2 == 0){
        return (true_column_index * 16) + true_row_index + (screen_index * 256);
    }
    if (true_column_index % 2 == 1){
        return (true_column_index * 16) + (15 - true_row_index) + (screen_index * 256);
    }

    return -1;
}



int LedMatrix::get_true_row_index(const int& screen_index, const int& row_index, const int& column_index)
{
    const int orientation { get_orientation(screen_index) };


    if (orientation == 0) {
        return row_index;
    }
    if (orientation == 1) {
        return column_index;
    }
    if (orientation == 2) {
        return 15 - row_index;
    }
    if (orientation == 3) {
        return 15 - column_index;
    }

    return -1;
}

int LedMatrix::get_true_column_index(const int& screen_index, const int& row_index, const int& column_index)
{
    const int orientation { get_orientation(screen_index) };


    if (orientation == 0) {
        return column_index;
    }
    if (orientation == 1) {
        return 15 - row_index;
    }
    if (orientation == 2) {
        return 15 - column_index;
    }
    if (orientation == 3) {
        return row_index;
    }

    return -1;
}



int LedMatrix::get_orientation(const int& screen_index)
{
    if (screen_index == 0) {
        return constants::LED_SETTINGS.BOAT_SCREEN_ORIENTATION;
    }
    if (screen_index == 1) {
        return constants::LED_SETTINGS.SHOT_SCREEN_ORIENTATION;
    }

    return -1;
}


uint32_t LedMatrix::get_32_bit_color(const constants::RGB& color)
{
    return pixels.Color(color.r, color.g, color.b);
}