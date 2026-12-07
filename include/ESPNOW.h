#pragma once
#include "GameLogic.h"
#include "constants.h"


namespace ESPNOW
{
    struct BoardsMessage {
        uint8_t boat_positions[constants::ROWS][constants::COLUMNS];
        uint8_t shot_positions[constants::ROWS][constants::COLUMNS];
        uint8_t game_state;
    };

    


    BoardsMessage serialize_boards(const Boards& boards)
    {
        BoardsMessage message{};

        for (int row = 0; row < constants::ROWS; row++) {
            for (int column = 0; column < constants::COLUMNS; column++) {

                message.boat_positions[row][column] =
                    static_cast<uint8_t>(boards.boat_positions[row][column]);

                message.shot_positions[row][column] =
                    static_cast<uint8_t>(boards.shot_positions[row][column]);
            }
        }

        message.game_state = static_cast<uint8_t>(boards.game_state);
        
        return message;
    }

    Boards deserialize_boards(const BoardsMessage& message)
    {
        Boards boards;

        for (int row = 0; row < constants::ROWS; row++) {
            for (int column = 0; column < constants::COLUMNS; column++) {

                boards.boat_positions[row][column] =
                    static_cast<BoardState>(message.boat_positions[row][column]);

                boards.shot_positions[row][column] =
                    static_cast<BoardState>(message.shot_positions[row][column]);
            }
        }

        boards.game_state = static_cast<GameState>(message.game_state);


        return boards;
    }
}