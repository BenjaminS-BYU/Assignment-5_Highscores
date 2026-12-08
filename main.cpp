/************************************************************************************************************************************************
 * Assignment 5
 * @author Benjamin Strong (ID s0536225) (DnD Class: Paladin 10 Rogue 3)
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
 * @lastupdate: 2026-12-07
 * @duedate:    2026-12-11
 *
 * 
 * TODO:
 * 
 * DONE:
 * 
 * FOR LATER:
 * have a meaningful way to load in the shots.txt, I could show to the user Shots taken:
 * A1
 * A2 and so on
 * Make a function to swap the first digits back to their corresponding letters 
 * 
 ***********************************************************************************************************************************************/

 /************************************************************** start of main.cpp *************************************************************/
#include "Battleship.h" // Includes: "Player.h" which includes ("Board.h"(Includes string), "Ship.h"(Includes string), and <vector>)
#include "functions.h" // No includes 
int main() {
	do {
	Player p("Player");
	p.makeBoard();
	p.placeShipsRandom();
	p.displayBoard();
	if (p.getNumOfShipsFloating() == 5) {
		Battleship game(p); /// create an instance of a battleship game with two players 
		game.runGame(); /// run the game
	}  // ask if the user wants to go again
	} while (askToRun());
	return 0;
}
/************************************************************** End of main.cpp *************************************************************/