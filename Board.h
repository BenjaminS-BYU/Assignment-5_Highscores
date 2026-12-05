#pragma once
#include <string>
class Board {
private:
	
	int size = 11, boardCol = 0, boardRow = 0;
	bool digitHere = false;
	bool shipOutOfBounds = false;
	std::string boardChar = "";
	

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
	 * @brief Make an empty board with a specified char
	 * @param boardChar the char to fill the board with
	 */
	void makeEmptyBoard(std::string boardChar);

	/**
	 * @brief Cout the board made
	 */
	const void drawBoard() const;

};