#include "Controls.h"
#include "constants.h"
#include "GameLogic.h"

#include <Arduino.h>
#include <vector>



// CONTROLS:

Controls::Controls()
{
}

void Controls::setup(const constants::PLAYER_CONTROL_PINS& control_pins)
{
	ok_button_pin_DT = control_pins.OK_BUTTON_DT;

	pinMode(ok_button_pin_DT, INPUT_PULLUP);

	row_knob.setup(
		control_pins.ROW_BUTTON_CLK,
		control_pins.ROW_BUTTON_DT
	);
	column_knob.setup(
		control_pins.COLUMN_BUTTON_CLK,
		control_pins.COLUMN_BUTTON_DT
	);
	orientation_knob.setup(
		control_pins.ORIENTATION_BUTTON_CLK,
		control_pins.ORIENTATION_BUTTON_DT
	);
}

void Controls::loop()
{
	if (digitalRead(ok_button_pin_DT) == LOW) {
		new_action_available = true;

		row_knob_value = row_knob.encoder_position;
		column_knob_value = column_knob.encoder_position;
		orientation_knob_value = orientation_knob.encoder_position;

		while (digitalRead(ok_button_pin_DT) == LOW) delay(10);
  	}
}






// ENCODER:

Controls::Encoder::Encoder()
{
}

void Controls::Encoder::setup(const int& clk, const int& dt)
{
	pin_CLK = clk;
	pin_DT = dt;

	pinMode(pin_DT, INPUT_PULLUP);
	pinMode(pin_CLK, INPUT_PULLUP);

	last_CLK = digitalRead(pin_CLK);

	attachInterruptArg(
        digitalPinToInterrupt(pin_CLK),
        encoder_ISR,
        this,
        CHANGE
    );
}

void Controls::Encoder::encoder_ISR(void* arg) {
    Encoder* self = static_cast<Encoder*>(arg);
    self->read_encoder();
}

void Controls::Encoder::read_encoder()
{
	current_CLK = digitalRead(pin_CLK);

	if (current_CLK != last_CLK) {
		if (digitalRead(pin_DT) != current_CLK) {
			encoder_position++;
			if (encoder_position >= 10){
				encoder_position = 0;
			}
		} else {
			encoder_position--;
			if (encoder_position <= 0){
				encoder_position = 9;
			}
		}
	}

	last_CLK = current_CLK;
}