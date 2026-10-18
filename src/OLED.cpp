#include "OLED.h"
#include <Arduino.h>
#include <vector>

#include <SPI.h>
#include <U8g2lib.h>

#include "constants.h"
#include "GameLogic.h"


OLED::OLED()
	: u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, /* clock=*/ 22, /* data= */ 21)
{
	u8g2.begin();
}

void OLED::draw_boat_screen() // std::vector<std::vector<BoatState>> boat_positions
{
	u8g2.firstPage();
	do {
    	u8g2.setFont(u8g2_font_ncenB14_tr);
    	u8g2.drawStr(0,15,"Boat screen");
  	} while ( u8g2.nextPage() );
  	delay(1000);
}

void OLED::draw_shot_screen(std::vector<std::vector<ShotState>> shot_positions)
{
	
}
