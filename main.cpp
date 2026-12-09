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
 * playing a game of battleship with a simple AI to place ships.
 * 
 * @lastupdate: 2026-12-09
 * @duedate:    2026-12-11
 *
 * 
 * TODO:
 * Add a good high score 
 * 
 * DONE:
 * 
 * KNOWN BUGS:
 * There is a bug where sometimes the ships when being placed will place over each other, this has happened maybe 3 times to me
 * 
 * FOR LATER:
 * 
 ***********************************************************************************************************************************************/

 /************************************************************** start of main.cpp *************************************************************/
#include "Battleship.h" // Includes: "Player.h" which includes ("Board.h"(Includes string), "Ship.h"(Includes string), and <vector>)
#include "functions.h" // No includes 
int main() {
	do {
		Battleship game; /// create an instance of a battleship game with two players 
		game.runGame();
	} while (askToRun());
	return 0;
}
/************************************************************** End of main.cpp *************************************************************/