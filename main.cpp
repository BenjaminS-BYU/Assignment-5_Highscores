/************************************************************************************************************************************************
 * Assignment 5
 * @author Benjamin Strong (ID s0536225) (DnD Class: Paladin 15 Rouge 5)
 * 
 * @brief Assignment 5 single player mode
 * 
 * @file main.cpp
 * 
 * @startdate 2026-12-05
 * 
 * @details The final assignment for CIT1154 C01. This assignment will deal with pulling data from a save file and 
 * playing a game of battleship with a simple randomness to place ships.
 * 
 * @lastupdate: 2026-12-11
 * @duedate:    2026-12-11
 *
 * KNOWN BUGS:
 * There is a bug where sometimes the ships when being placed will place over each other, this has happened maybe 3 times to me
 * 
 * FOR NEXT TIME:
 * I think I would make either a file class or struct that would deal with all the saving and loading in this program, also maybe a random class
 * so I could use it on multiple classes
 * Use a dictionary or I guess HashMap to keep track of the leaderboard to better organize it.
 * 
 ***********************************************************************************************************************************************/

 /************************************************************** start of main.cpp *************************************************************/
#include "Battleship.h" // Includes: "Player.h"(Includes: "Board.h"(Includes: "Ship.h"(Includes: string), "functions.h"(Includes: <windows.h>)) and <vector>)
#include "functions.h" // Includes: <windows.h>
int main() {
	do {
		Battleship game; /// create an instance of a battleship game 
		game.runGame(); // Houses all the player moves and logic of the game
	} while (askToRun());
	return 0;
}
/************************************************************** End of main.cpp *************************************************************/