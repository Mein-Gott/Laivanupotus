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
}



void LedMatrix::update_boat_screen(std::vector<std::vector<BoatState>> boat_positions)
{
    for (int game_row = 0; game_row < constants::ROWS; ++game_row) {
        for (int game_column = 0; game_column < constants::COLUMNS; ++game_column) {
            const int offset_row {game_row + constants::LED_SETTINGS.TOP_OFFSET};
            const int offset_column {game_column + constants::LED_SETTINGS.LEFT_OFFSET};

            if (boat_positions[game_row][game_column] == BoatState::empty_no_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, offset_row, offset_column), pixels.Color(158, 175, 240));
            }
            else if (boat_positions[game_row][game_column] == BoatState::empty_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, offset_row, offset_column), pixels.Color(184, 175, 0));
            }
            else if (boat_positions[game_row][game_column] == BoatState::boat_no_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, offset_row, offset_column), pixels.Color(0, 22, 105));
            }
            else if (boat_positions[game_row][game_column] == BoatState::boat_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, offset_row, offset_column), pixels.Color(184, 0, 0));
            }
            else if (boat_positions[game_row][game_column] == BoatState::boat_shipwreck)
            {
                pixels.setPixelColor(get_pixel_index(0, offset_row, offset_column), pixels.Color(184, 80, 0));
            }
        }
    }

    pixels.show();
}

void LedMatrix::update_shot_screen(std::vector<std::vector<ShotState>> shot_positions)
{
    for (int game_row = 0; game_row < constants::ROWS; ++game_row) {
        for (int game_column = 0; game_column < constants::COLUMNS; ++game_column) {
            const int offset_row {game_row + constants::LED_SETTINGS.TOP_OFFSET};
            const int offset_column {game_column + constants::LED_SETTINGS.LEFT_OFFSET};

            if (shot_positions[game_row][game_column] == ShotState::empty_no_shot)
            {
                pixels.setPixelColor(get_pixel_index(1, offset_row, offset_column), pixels.Color(158, 175, 240));
            }
            else if (shot_positions[game_row][game_column] == ShotState::empty_shot)
            {
                pixels.setPixelColor(get_pixel_index(1, offset_row, offset_column), pixels.Color(184, 175, 0));
            }
            else if (shot_positions[game_row][game_column] == ShotState::boat_shot)
            {
                pixels.setPixelColor(get_pixel_index(1, offset_row, offset_column), pixels.Color(184, 0, 0));
            }
            else if (shot_positions[game_row][game_column] == ShotState::boat_shipwreck)
            {
                pixels.setPixelColor(get_pixel_index(1, offset_row, offset_column), pixels.Color(184, 80, 0));
            }
        }
    }

    pixels.show();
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