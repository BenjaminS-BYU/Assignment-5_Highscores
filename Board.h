#pragma once
#include "Ship.h" // Includes: string
#include "functions.h" //Includes: <windows.h>
class Board {
private:
	
	int size = 11, boardCol = 0, boardRow = 0; // the size of the board and the current column/row
	int shipsPlaced = 0; // Keeps track if all the ships are placed
	bool digitHere = false; // keeps track it there is a digit
	bool shipOutOfBounds = false; // Keeps track of ships out of bounds
	std::string boardChar = ""; //The char to fill the board with 
	std::string alpha[11] = { "   ", " A ", " B ", " C ", " D ", " E ", " F ", " G ", " H ", " I ", " J " }; /// initalize the row of letters with spaces and an empty space for the top left corrner

	

public:
	/**
	 * @brief make an 11x11 array
	 * make this public so it can be accessed easier
	 */
	std::string board[11][11] = {};

	/* ctor is just default */

	
	// Accessors 
		/**
	 * @brief getter for the board row
	 * @return int for the board row
	 * 
	 * @details This is nice to have so that when I need to access the boards row
	 * and column I can set it to the values then access them for quick access
	 * @see getBoardCol()
	 */
	int getBoardRow() const;
	/**
	 * @brief getter for the current board col
	 * @return the col number
	 */
	int getBoardCol() const;
	/**
	 * @brief getter for the char given
	 * @return return the string for the char
	 * maybe a little confusing to get a char but give a string... oh well
	 */
	std::string getBoardChar() const;
	/**
	 * @brief getter for the boards size
	 * @return the size of one side of the board (should be 11)
	 */
	int getBoardSize() const;

	/**
	 * @brief get digitHere member
	 */
	bool getDigitHere() const;

	/**
	 * @brief get shipOutOfBounds member
	 */
	bool getShipOOB() const;




	// Mutators
	/**
	 * @brief setter for the correct row 
	 * @param currentBoardRow the int to set it to
	 */
	void setBoardRow(int currentBoardRow);
	/**
	 * @brief setter for the board column
	 * @param currentBoardCol the column to set it to
	 */
	void setBoardCol(int currentBoardCol);
	/**
	 * @brief set the char of the board to fill with a string
	 * @param c the string to set it to
	 * @details this will be useful ina two player game that needs to distinguish between 
	 * two boards
	 */
	void setBoardChar(std::string c);
	/**
	 * @brief setter for a hit on the board
	 * @param row the row it hits
	 * @param col the colnum to hit
	 * @param hitStatus the hit status to see if a hit was successful or not
	 */
	void setHit(int row, int col, bool hitStatus);

	/**
	 * @brief make digitHere true or false
	 * @param dH the bool to set digitHere to
	 */
	void setDigitHere(bool dH);

	/**
	 * @brief set shipOutOfBounds true or false
	 * @param shipOOB The bool to set shipOutOfBounds to 
	 */
	void setShipOOB(bool shipOOB);




	/**
	 * @brief Make an empty board with a specified char
	 * @param boardChar the char to fill the board with
	 */
	void makeEmptyBoard(std::string boardChar);

	/**
	 * @brief Cout the board made
	 */
	void drawBoard();

	/**
	 * @brief Check to see if the info given can place a ship
	 * @return 
	 */
	bool canPlace(Ship& curShip);

	/**
	 * @brief Checks the current spot to see if a ship is there
	 */
	bool isSpotGood(int boardRow, int boardCol);

	/**
	 * @brief sets the ship in a horizontal alignment 
	 * @param Ship& the current ship being placed
	 */
	void horizontalAlignment(Ship& curShip);
	/**
	 * @brief sets the ship in a vertical alignment
	 * @param Ship& the current ship being placed
	 */
	void verticalAlignment(Ship& curShip);

	/**
	 * @brief Make the board row and column both 0
	 */
	void zeroBoardRC();

	/**
	 * @brief For the board to move over a column
	 */
	void increaseBoardCol();
};