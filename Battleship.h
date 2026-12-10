#pragma once
#include "Player.h" // Includes: "Board.h"(Includes "Ship.h"(Includes string), "functions.h"(Includes: <windows.h>)), and vector

/**
 * @brief A Battleship class to house all the processes and states of a game of battleship
 */
class Battleship {
private:
	Player player1{"Player"}; // Player is initialized
	Board emptyBoard; // create an empty board to show to the user
	bool running = true; // keeps track of the running state of the game

public:

	// Accessors
	/**
	 * @brief Get what is in the running variable
	 * @return true if running is true
	 * @see setRunning
	 */
	bool getRunning() const;


	// Mutators
	/**
	 * @brief change the state of running
	 * @param s the bool param to change the tunning variable
	 * @see isRunning()
	 */
	void setRunning(bool s);



	/**
	 * @brief The function that houses the state of play, this will check if running is true or not
	 */
	void runGame();

	/**
	 * @brief Houses the end state of the game played
	 * @details This will cout some message about how many shots
	 * were taken, hits, misses, and accuracy and then some stuff about
	 * saving and showing some highscore stuff
	 */
	void endState();

	/**
	 * @brief Just a way to clear the screen and set the cursor to the top of the screen
	 * @details found this out from a quick google search
	 */
	void clearScreen();
	

	/**
	 * @brief load the board from the shotsBoard.txt file
	 */
	void loadBoard();

	/**
	 * @brief saves the board to the shotsBoard.txt file
	 */
	void saveBoard();

	/**
	 * @brief a simple function to show what is in the highScores.txt file but only the names to the score
	 */
	void seeHS();

	/**
	 * @brief ask to see the highScore's info
	 */
	void askToSeeHS();

};