#pragma once

namespace constants
{
    constexpr int ROWS { 10 };
    constexpr int COLUMNS { 10 };

    constexpr int BOAT_LENGTHS[6] = {5, 4, 3, 3, 2, 1};
    constexpr int NUMBER_OF_BOATS { 6 }; // Has to match the length of the BOAT_LENGTHS array
    constexpr int BOAT_AREA { 18 }; // Has to match the sum of the BOAT_LENGTHS array

	constexpr bool RUN_IN_DEBUG_MODE{ false };
	constexpr int BAUD_RATE{ 115200 };


    struct PLAYER_CONTROL_PINS {
        int ROW_BUTTON_CLK { 0 };
        int ROW_BUTTON_DT { 0 };

        int COLUMN_BUTTON_CLK { 0 };
        int COLUMN_BUTTON_DT { 0 };

        int ORIENTATION_BUTTON_CLK { 0 };
        int ORIENTATION_BUTTON_DT { 0 };

        int OK_BUTTON_DT { 0 };

        PLAYER_CONTROL_PINS(int row_clk, int row_dt, int column_clk, int column_dt, int orientation_clk, int orientation_dt, int ok_dt)
    	: ROW_BUTTON_CLK(row_clk),
        ROW_BUTTON_DT(row_dt),
        COLUMN_BUTTON_CLK(column_clk),
        COLUMN_BUTTON_DT(column_dt),
        ORIENTATION_BUTTON_CLK(orientation_clk),
        ORIENTATION_BUTTON_DT(orientation_dt),
        OK_BUTTON_DT(ok_dt)
        {
        }
    };

    const PLAYER_CONTROL_PINS PLAYER_1_CONTROL_PINS {32, 33, 25, 26, 27, 14, 4};

    constexpr int I2C_SCL_PIN { 22 };
    constexpr int I2C_SDA_PIN { 21 };
}