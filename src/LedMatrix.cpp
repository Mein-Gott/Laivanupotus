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



void LedMatrix::updateBoatScreen(std::vector<std::vector<BoardState>> boats)
{
    boat_positions = boats; // Save updated values to let cursor change values safely

    for (int game_row = 0; game_row < constants::ROWS; ++game_row)
    {
        for (int game_column = 0; game_column < constants::COLUMNS; ++game_column)
        {
            setToCorrespondingColor(0, game_row, game_column, boat_positions[game_row][game_column]);
        }
    }

    pixels.show();
}

void LedMatrix::updateShotScreen(std::vector<std::vector<BoardState>> shots)
{
    shot_positions = shots;

    for (int game_row = 0; game_row < constants::ROWS; ++game_row)
    {
        for (int game_column = 0; game_column < constants::COLUMNS; ++game_column)
        {
            setToCorrespondingColor(1, game_row, game_column, shot_positions[game_row][game_column]);
        }
    }

    pixels.show();
}


void LedMatrix::updateGameState(const GameState& state)
{
    if (state != game_state)
    {
        updateCursor(previous_cursor_row_index, previous_cursor_column_index, previous_cursor_orientation);
        game_state = state;
    }
}


void LedMatrix::updateCursor(const int& row_index, const int& column_index, const int& orientation)
{
    int current_board_index { 0 };

    if (game_state == GameState::place_boats) {
        current_board_index = 0;
    } else {
        current_board_index = 1;
    }


    // Revert old cursor and cue
    revertPreviousCursorLocation(row_index, column_index, orientation);
    revertPreviousCueLocation(row_index, column_index, orientation);

    // Light new cursor position
    setToCorrespondingColor(current_board_index, row_index, column_index, BoardState::cursor);

    // Light new orientation cue
    if (game_state == GameState::place_boats)
    {
        const int cue_row_index { RelativeIndex::getRowIndex(row_index, 1, orientation) };
        const int cue_column_index { RelativeIndex::getColumnIndex(column_index, 1, orientation) };

        if (cue_row_index != -1 && cue_column_index != -1){  // Show only if cue is in bounds
            setToCorrespondingColor(0, cue_row_index, cue_column_index, BoardState::orientation_cue);
        }
    }

    updatePreviousCursorPositions(row_index, column_index, orientation);
    pixels.show();
}

void LedMatrix::revertPreviousCursorLocation(const int& row_index, const int& column_index, const int& orientation)
{
    std::vector<std::vector<BoardState>> previous_board_matrix;

    if (previous_screen_index == 0){
        previous_board_matrix = boat_positions;
    } else {
        previous_board_matrix = shot_positions;
    }


    setToCorrespondingColor(previous_screen_index,
        previous_cursor_row_index,
        previous_cursor_column_index,
        previous_board_matrix[previous_cursor_row_index][previous_cursor_column_index]
    );
}

void LedMatrix::revertPreviousCueLocation(const int& row_index, const int& column_index, const int& orientation)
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
        setToCorrespondingColor(0,
            previous_cue_row_index,
            previous_cue_column_index,
            boat_positions[previous_cue_row_index][previous_cue_column_index]
        );
    }
}

void LedMatrix::updatePreviousCursorPositions(const int& row_index, const int& column_index, const int& orientation)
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



void LedMatrix::setToCorrespondingColor(const int& screen_index, const int& game_row_index, const int& game_column_index, const BoardState& board_state)
{
    const int offset_row {game_row_index + constants::LED_SETTINGS.TOP_OFFSET};
    const int offset_column {game_column_index + constants::LED_SETTINGS.LEFT_OFFSET};
    const uint32_t color_32_bit { get32BitColor(constants::COLORS::BOARD_STATE_COLORS[static_cast<int>(board_state)]) };

    pixels.setPixelColor(getPixelIndex(screen_index, offset_row, offset_column), color_32_bit);
}


int LedMatrix::getPixelIndex(const int& screen_index, const int& row_index, const int& column_index)
{
    int true_row_index { getTrueRowIndex(screen_index, row_index, column_index) };
    int true_column_index  { getTrueColumnIndex(screen_index, row_index, column_index) };


    if (true_column_index % 2 == 0){
        return (true_column_index * 16) + true_row_index + (screen_index * 256);
    }
    if (true_column_index % 2 == 1){
        return (true_column_index * 16) + (15 - true_row_index) + (screen_index * 256);
    }

    return -1;
}



int LedMatrix::getTrueRowIndex(const int& screen_index, const int& row_index, const int& column_index)
{
    const int orientation { getOrientation(screen_index) };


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

int LedMatrix::getTrueColumnIndex(const int& screen_index, const int& row_index, const int& column_index)
{
    const int orientation { getOrientation(screen_index) };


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



int LedMatrix::getOrientation(const int& screen_index)
{
    if (screen_index == 0) {
        return constants::LED_SETTINGS.BOAT_SCREEN_ORIENTATION;
    }
    if (screen_index == 1) {
        return constants::LED_SETTINGS.SHOT_SCREEN_ORIENTATION;
    }

    return -1;
}


uint32_t LedMatrix::get32BitColor(const constants::RGB& color)
{
    return pixels.Color(color.r, color.g, color.b);
}