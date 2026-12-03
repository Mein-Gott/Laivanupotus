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
    for (int row = 0; row < constants::ROWS; ++row) {
        for (int column = 0; column < constants::COLUMNS; ++column) {
            if (boat_positions[row][column] == BoatState::empty_no_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, row, column), pixels.Color(0, 150, 0));
            }
            else if (boat_positions[row][column] == BoatState::empty_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, row, column), pixels.Color(16, 45, 230));
            }
            else if (boat_positions[row][column] == BoatState::boat_no_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, row, column), pixels.Color(16, 230, 16));
            }
            else if (boat_positions[row][column] == BoatState::boat_shot)
            {
                pixels.setPixelColor(get_pixel_index(0, row, column), pixels.Color(230, 37, 16));
            }
            else if (boat_positions[row][column] == BoatState::boat_shipwreck)
            {
                pixels.setPixelColor(get_pixel_index(0, row, column), pixels.Color(94, 51, 1));
            }
        }
    }

    pixels.show();
}

void LedMatrix::update_shot_screen(std::vector<std::vector<ShotState>> shot_positions)
{
    for (int row = 0; row < constants::ROWS; ++row) {
        for (int column = 0; column < constants::COLUMNS; ++column) {
            if (shot_positions[row][column] == ShotState::empty_no_shot)
            {
                pixels.setPixelColor(get_pixel_index(1, row, column), pixels.Color(250, 215, 175));
            }
            else if (shot_positions[row][column] == ShotState::empty_shot)
            {
                pixels.setPixelColor(get_pixel_index(1, row, column), pixels.Color(16, 45, 230));
            }
            else if (shot_positions[row][column] == ShotState::boat_shot)
            {
                pixels.setPixelColor(get_pixel_index(1, row, column), pixels.Color(230, 37, 16));
            }
            else if (shot_positions[row][column] == ShotState::boat_shipwreck)
            {
                pixels.setPixelColor(get_pixel_index(1, row, column), pixels.Color(94, 51, 1));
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