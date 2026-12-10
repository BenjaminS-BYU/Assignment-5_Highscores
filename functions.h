#pragma once
#include <windows.h> // for colors! Claude helped me find this, only works on windows 
/**
	 * @brief ask the user if they want to run the game again
	 * @return true if they say Y
	 */
bool askToRun();

/**
	 * @brief A color setter for text
	 * @param color the number value for the color
	 */
void setColor(int color);