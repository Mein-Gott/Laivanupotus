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
}