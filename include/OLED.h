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
    void begin();

    void draw_boat_screen(); // std::vector<std::vector<BoatState>> boat_positions
    // void draw_shot_screen(std::vector<std::vector<ShotState>> shot_positions);


private: 
    U8G2_SSD1306_128X64_NONAME_F_HW_I2C screen;

private:
};