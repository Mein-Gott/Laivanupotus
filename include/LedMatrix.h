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

    void update_boat_screen(std::vector<std::vector<BoatState>> boat_positions);
    void update_shot_screen(std::vector<std::vector<ShotState>> shot_positions);

    
private:
    int get_pixel_index(const int& screen_index, const int& row_index, const int& column_index);

    int get_true_row_index(const int& screen_index, const int& row_index, const int& column_index);
    int get_true_column_index(const int& screen_index, const int& row_index, const int& column_index);

    int get_orientation(const int& screen_index);


private: 
    Adafruit_NeoPixel pixels;
};