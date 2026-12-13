/*
 Rui Santos
 Complete project details at https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/
  Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files.
  The above copyright notice and this permission notice shall be included in all
 copies or substantial portions of the Software.
*/


#include "LedMatrix.h"
#include "GameLogic.h"
#include "Controls.h"
#include "ESPNOW.h"

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <cstdint>

GameLogic gameLogic;
LedMatrix ledMatrix;
Controls* controls = nullptr;

esp_now_peer_info_t peerInfo;

uint8_t receiver_MAC_address[6];



void send_matrices_to_secondary_board()
{
	const Boards boards{
		gameLogic.getBoatPositions(1),
		gameLogic.getShotPositions(1),
		gameLogic.getGameState()
	};

	ESPNOW::BoardsMessage message = ESPNOW::serializeBoards(boards);

	esp_err_t result = esp_now_send(
		receiver_MAC_address,
		reinterpret_cast<const uint8_t*>(&message),
		sizeof(message)
	);

	if (result != ESP_OK) {
		Serial.println("Error sending the matrices");
	}
}

void main_board_cycle(Action action)
{
	gameLogic.continueGame(action);

	// UPDATE MAIN BOARD LED MATRICES
	ledMatrix.updateBoatScreen(gameLogic.getBoatPositions(constants::PLAYER_DEVICE_INDEX));
	ledMatrix.updateShotScreen(gameLogic.getShotPositions(constants::PLAYER_DEVICE_INDEX));
	ledMatrix.updateGameState(gameLogic.getGameState());

	// UPDATE SECONDARY BOARD LED MATRICES
	send_matrices_to_secondary_board();
}


void on_received_action(const esp_now_recv_info_t* info, const uint8_t* incomingData, int len)
{
    if (len != sizeof(Action)) {
        Serial.println("Invalid Action size");
        return;
    }

    Action action;
    memcpy(&action, incomingData, sizeof(action));

    main_board_cycle(action);
}


void on_received_matrices(const esp_now_recv_info_t* info, const uint8_t* incomingData, int len)
{
    if (len != sizeof(ESPNOW::BoardsMessage)) {
        Serial.println("Invalid BoardsMessage size");
        return;
    }

    ESPNOW::BoardsMessage message;
    memcpy(&message, incomingData, sizeof(message));

    Boards boards = ESPNOW::deserializeBoards(message);

    ledMatrix.updateBoatScreen(boards.boat_positions);
    ledMatrix.updateShotScreen(boards.shot_positions);
    ledMatrix.updateGameState(boards.game_state);
}






void setup_ESP_NOW()
{
	if (constants::PLAYER_DEVICE_INDEX == 0) {
		memcpy(receiver_MAC_address, constants::SECONDARY_BOARD_MAC_ADDRESS, 6);
	} else {
		memcpy(receiver_MAC_address, constants::MAIN_BOARD_MAC_ADDRESS, 6);
	}

	WiFi.mode(WIFI_STA);

	if (esp_now_init() != ESP_OK) {
    	Serial.println("Error initializing ESP-NOW");
    	return;
  	}

	if (constants::PLAYER_DEVICE_INDEX == 0) {
		esp_now_register_recv_cb(on_received_action);
	} else if (constants::PLAYER_DEVICE_INDEX == 1) {
		esp_now_register_recv_cb(on_received_matrices);
	}

	memcpy(peerInfo.peer_addr, receiver_MAC_address, 6);
  	peerInfo.channel = 0;  
  	peerInfo.encrypt = false;

	if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    	Serial.println("Failed to add peer");
    	return;
  	}
}

void setup()
{
	if (constants::RUN_IN_DEBUG_MODE){
		Serial.begin(constants::BAUD_RATE);
	}

	controls = new Controls();
    controls->setup(constants::CONTROL_PINS);

	ledMatrix.setup();

	setup_ESP_NOW();

	if (constants::PLAYER_DEVICE_INDEX == 0)
	{
		ledMatrix.updateBoatScreen(gameLogic.getBoatPositions(0));
		ledMatrix.updateShotScreen(gameLogic.getShotPositions(0));

		send_matrices_to_secondary_board();
	}
}



void send_action_to_main_board(Action action)
{
	esp_err_t result = esp_now_send(receiver_MAC_address, (uint8_t *) &action, sizeof(action));
	
	if (result != ESP_OK) {
		Serial.println("Error sending the data");
	}
}



void loop()
{
	controls->loop();

	if (controls->new_cursor_position_available)
	{
		ledMatrix.updateCursor(controls->row_knob_value, controls->column_knob_value, controls->orientation_knob_value);

		controls->new_cursor_position_available = false;
	}

	if (controls->new_action_available)
	{
		Action action{
			constants::PLAYER_DEVICE_INDEX,
			controls->row_knob_value,
			controls->column_knob_value,
			controls->orientation_knob_value
		};

		if (constants::PLAYER_DEVICE_INDEX == 0)
		{
			main_board_cycle(action);
		}
		else if (constants::PLAYER_DEVICE_INDEX == 1)
		{
			send_action_to_main_board(action);
		}

		controls->new_action_available = false;
	}
}