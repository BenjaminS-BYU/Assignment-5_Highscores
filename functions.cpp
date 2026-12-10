#include "functions.h"
#include <iostream>
#include <format>
#include <string>


bool askToRun()
{// just ask the user if they want to go again
	std::string saveGameOrNot = "";
	bool validInput = false;
	do {
		std::cout << "\nWould you like to play again? (Y/N): ";
		std::getline(std::cin, saveGameOrNot);
		for (char c : saveGameOrNot) {
			if (toupper(c) != 'Y' && toupper(c) != 'N') {
				validInput = false;
				continue;
			}
			else if (toupper(c) == 'Y') {
				return true;
			}
			else if (toupper(c) == 'N') {
				return false;
			}
		}
		if (!validInput) {
			std::cout << std::format("\n'{}' is invalid input.\n", saveGameOrNot);
		}
	} while (!validInput);
	return false;
}

void setColor(int color) {
	// again Claude helped me with making this color function
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
