#pragma once
#include <cstdint>


namespace constants
{
    // Main board ('0') keeps track of the game state. Upload to one board with this set to '0' and the other with '1'.
    // Set the MAC-addresses below to match the choice of main and secondary board
    constexpr int PLAYER_DEVICE_INDEX { 0 };
    constexpr int ROWS { 10 };
    constexpr int COLUMNS { 10 };

    constexpr int BOAT_LENGTHS[6] = {5, 4, 3, 3, 2, 1};
    constexpr int NUMBER_OF_BOATS { 6 }; // Has to match the length of the BOAT_LENGTHS array
    constexpr int BOAT_AREA { 18 }; // Has to match the sum of the BOAT_LENGTHS array

	constexpr bool RUN_IN_DEBUG_MODE{ true };
	constexpr int BAUD_RATE{ 115200 };


    struct PLAYER_CONTROL_PINS {
        int ROW_BUTTON_CLK;
        int ROW_BUTTON_DT;

        int COLUMN_BUTTON_CLK;
        int COLUMN_BUTTON_DT;

        int ORIENTATION_BUTTON_CLK;
        int ORIENTATION_BUTTON_DT;

        int OK_BUTTON_DT;

        // Some encoders seem to prefer doing two steps with one click
        bool USING_DOUBLE_STEPPING_ENCODERS;

        constexpr PLAYER_CONTROL_PINS(int row_clk = 32, int row_dt = 33, int column_clk = 25, int column_dt = 26, int orientation_clk = 27, int orientation_dt = 14, int ok_dt = 4, bool is_double_stepping = false)
    	: ROW_BUTTON_CLK(row_clk),
        ROW_BUTTON_DT(row_dt),
        COLUMN_BUTTON_CLK(column_clk),
        COLUMN_BUTTON_DT(column_dt),
        ORIENTATION_BUTTON_CLK(orientation_clk),
        ORIENTATION_BUTTON_DT(orientation_dt),
        OK_BUTTON_DT(ok_dt),
        USING_DOUBLE_STEPPING_ENCODERS(is_double_stepping)
        {
        }
    };

    // Only one shared control pin layout is sadly possible, so make the control pin connections identical for each board
    constexpr PLAYER_CONTROL_PINS CONTROL_PINS {32, 33, 25, 26, 27, 14, 4, true};


    // For OLED-screen
    constexpr int I2C_SCL_PIN { 22 };
    constexpr int I2C_SDA_PIN { 21 };


    struct PLAYER_LED_SETTINGS {
        int LED_PIN;
        int PLAYER_LED_PIXEL_COUNT;

        int BOAT_SCREEN_ORIENTATION;
        int SHOT_SCREEN_ORIENTATION;

        int LEFT_OFFSET; // Used to center the game board
        int TOP_OFFSET; // Used to center the game board

        int BRIGHTNESS; // 0 - 255

        constexpr PLAYER_LED_SETTINGS(int led_pin = 18, int player_led_pixel_count = 512,
            int boat_screen_orientation = 0, int shot_screen_orientation = 0, 
            int left_offset = 3, int top_offset = 3,
            int brightness = 20
        )
    	: LED_PIN(led_pin),
        PLAYER_LED_PIXEL_COUNT(player_led_pixel_count),
        BOAT_SCREEN_ORIENTATION(boat_screen_orientation),
        SHOT_SCREEN_ORIENTATION(shot_screen_orientation),
        LEFT_OFFSET(left_offset),
        TOP_OFFSET(top_offset),
        BRIGHTNESS(brightness)
        {
        }
    };

    constexpr PLAYER_LED_SETTINGS LED_SETTINGS {18, 512, 0, 0, 3, 3, 20};



    struct RGB {
        uint8_t r;
        uint8_t g;
        uint8_t b;
    };

    namespace COLORS {
        constexpr RGB EMPTY_NO_SHOT {20, 20, 20};
        constexpr RGB EMPTY_SHOT {184, 175, 0};
        constexpr RGB BOAT_NO_SHOT {0, 22, 105};
        constexpr RGB BOAT_SHOT {184, 0, 0};
        constexpr RGB BOAT_SHIPWRECK {184, 80, 0};
        constexpr RGB CURSOR { 11, 219, 67 };
        constexpr RGB ORIENTATION_CUE { 104, 168, 121 };

        // Has the same order as 'enum class BoardState' in GameLogic.h,
        // allows for conversion to indices
        constexpr RGB BOARD_STATE_COLORS[] = {
            COLORS::EMPTY_NO_SHOT,
            COLORS::EMPTY_SHOT,
            COLORS::BOAT_NO_SHOT,
            COLORS::BOAT_SHOT,
            COLORS::BOAT_SHIPWRECK,
            COLORS::CURSOR,
            COLORS::ORIENTATION_CUE
        };
    }



    constexpr uint8_t MAIN_BOARD_MAC_ADDRESS[] = {0x2C, 0xBC, 0xBB, 0x0C, 0xF6, 0xC4};
    constexpr uint8_t SECONDARY_BOARD_MAC_ADDRESS[] = {0xB0, 0xCB, 0xD8, 0x7D, 0x59, 0x60};
}