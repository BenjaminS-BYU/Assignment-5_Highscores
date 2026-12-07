#pragma once
#include <string>
#include <random>
/**
* @class Ship
* @brief A class for the ships you will place
* 
* @details This class will have variables for its name how many holes a ship can have
* expand further in development to know if a ship is already placed
* if a ship hits another ship while being placed
* if a ship gets hit from a shot
*/
class Ship {
private:
	int shipSize = 0; // save the ship size 
	std::string name = ""; // ship name
	int colNum = 0, rowNum = 0; // its starting row and col
	int amountOfHits = 0, pieceNum = 0; // save it's hits, and the number it is set down with 
	bool isSunk = false, isFloating = false; // keep track if the ship is sunk or not
	int alignNum = 0;
	int shipPieceCounter = 0, endRowSpot = 0;
	bool rowIsChecked = false, colIsChecked = false;

public:
	/**
	* Ship ctor
	* inline only defined here not anywhere else
	* @param s the size of the ship
	* @param n the name
	* @param pN the placement number
	*/
	inline Ship(int s, std::string n, int pN) : shipSize(s), name(n), pieceNum(pN) {}

	// Accessors
	/**
	* @brief Getter for name
	* no setter due to being initialized and set constant in the ctor when initialized
	*/
	std::string getName() const;

	/**
	* @brief Getter for ship size
	* no setter due to being initialized and set constant in the ctor when initialized
	*/
	int getShipSize() const;
	/**
	 * @brief a getter for rowNum
	 * @see setRowNum
	 */
	int getRowNum() const;
	/**
	 * @brief getter for col num
	 * @return what ship's colNum is
	 * @see setColNum()
	 */
	int getColNum() const;
	/**
	 * @brief a getter for ship hits
	 * @return hits
	 */
	int getAmountOfHits() const;
	/**
	 * @brief getter for the ship's pieceNum
	 * @return pieceNum
	 */
	int getPieceNum() const;
	/**
	 * @brief getter for isSunk
	 * @return isSunk's status
	 */
	bool getIsSunk() const;

	int getAlignNum() const;
	int getShipPieceCounter() const;
	int getEndRowSpot() const;
	bool getRowIsChecked() const;
	bool getColIsChecked() const;
	bool getIsFloating() const;




	// Mutators
	/**
	 * @brief setter for the ships row
	 * @param row the number given
	 * @see getRowNum()
	 */
	void setRowNum(int row);
	
	/**
	 * @brief setter for col num
	 * @param col the column number given
	 * @see getColNum
	 */
	void setColNum(int col);
	/**
	 * @brief set the isSunk variable
	 * @param sunkOrNah the bool to set it to
	 */
	void setIsSunk(bool sunkOrNah);

	void setAlignNum(int aN);
	void setEndRowSpot(int endSpot);
	void setRowIsChecked(bool set);
	void setColIsChecked(bool set);
	void setShipPieceCounter(int set);
	void setIsFloating(bool set);

	




	void setRandomPlacement();
	/**
	 * @brief a quick iterator for the ships row
	 */
	void nextRow();
	void nextCol();


	 /**
	  * @brief an incrementor for current hits
	  */
	void increaseHits();

	int randNum(int amount);

	void increaseShipRowEnd();
	void increaseShipPieceCounter();
	
};