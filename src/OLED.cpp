#include "OLED.h"
#include <Arduino.h>
#include <vector>

#include <SPI.h>
#include <U8g2lib.h>

#include "constants.h"
#include "GameLogic.h"


OLED::OLED()
	: screen(
		U8G2_R0,
		/* reset=*/ U8X8_PIN_NONE,
		/* clock=*/ 22,
		/* data= */ 21
	)
{

}

void OLED::begin()
{
	screen.begin();
}

void OLED::draw_boat_screen() // std::vector<std::vector<BoatState>> boat_positions
{
	screen.firstPage();
	do {
    	screen.setFont(u8g2_font_ncenB14_tr);
    	screen.drawStr(0,15,"Boat u8g2");
  	} while ( screen.nextPage() );
  	delay(1000);
}

// void OLED::draw_shot_u8g2(std::vector<std::vector<ShotState>> shot_positions)
// {
	
// }
