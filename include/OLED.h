#pragma once
#include <Arduino.h>
#include <vector>

#include <SPI.h>
#include <U8g2lib.h>

#include "constants.h"
#include "GameLogic.h"



class OLED {
public:
	OLED();
    void setup();

    void draw_screens();
    void update_boat_screen(const int& player_id, std::vector<std::vector<BoardState>> boat_positions);
    void update_shot_screen(const int& player_id, std::vector<std::vector<BoardState>> shot_positions);
    

private: 
    U8G2_SSD1306_128X64_NONAME_F_HW_I2C screen;


    std::vector<std::vector<BoardState>> first_player_boat_positions;
    std::vector<std::vector<BoardState>> first_player_shot_positions;

    std::vector<std::vector<BoardState>> second_player_boat_positions;
    std::vector<std::vector<BoardState>> second_player_shot_positions;
};