#pragma once

namespace constants
{
    inline constexpr int ROWS { 10 };
    inline constexpr int COLUMNS { 10 };

    inline constexpr int BOAT_LENGTHS[6] = {5, 4, 3, 3, 2, 1};
    inline constexpr int NUMBER_OF_BOATS = 6; // Has to match the length of the BOAT_LENGTHS array
    inline constexpr int BOAT_AREA = 18; // Has to match the sum of the BOAT_LENGTHS array

	inline constexpr bool RUN_IN_DEBUG_MODE{false};
	inline constexpr int BAUD_RATE{ 9600 };
}