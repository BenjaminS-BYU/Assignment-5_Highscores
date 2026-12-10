#pragma once
#include <string>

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
	bool isFloating = false; // keep track if the ship is sunk or not
	int alignNum = 0; // 1 for horizontal, 2 for vertical
	int shipPieceCounter = 0, endRowSpot = 0; // counter for how many ship piece's are placed and the end spot placed
	bool rowIsChecked = false, colIsChecked = false; // to keep track if the ship's placement on the board has been checked
	int hitToSink = 0; //keep track of how many hits it takes to sink a ship
	bool isHit = false; // keep track if the ship has been hit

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
	 * @brief get the alignment number
	 */
	int getAlignNum() const;

	/**
	 * @brief Get the counter for how many piece's of a ship has been placed
	 */
	int getShipPieceCounter() const;

	/**
	 * @brief get the end of a ship
	 */
	int getEndRowSpot() const;

	/**
	 * @brief Get the bool for row is checked
	 */
	bool getRowIsChecked() const;

	/**
	 * @brief Get the bool for col is checked
	 */
	bool getColIsChecked() const;

	/**
	 * @brief getter for if the ship was placed
	 */
	bool getIsFloating() const;

	/**
	 * @brief getter for the counter of how many hits it takes to sink a ship
	 */
	int getHitToSink() const;

	/**
	 * @brief Getter for if a ship is hit
	 */
	bool getIsHitShip() const;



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
	 * @brief Set the alignNum with an int
	 * @param aN the alignNum to set it to
	 */
	void setAlignNum(int aN);

	/**
	 * @brief Set the end spot for a ship
	 * @param the end spot int to set it to
	 */
	void setEndRowSpot(int endSpot);
	/**
	 * @brief set the rowIsChecked 
	 * @param the bool to set it to
	 */
	void setRowIsChecked(bool set);
	/**
	 * @brief set colIsChecked
	 * @param set the bool to set it to
	 */
	void setColIsChecked(bool set);
	/**
	 * @brief set the ShipPieceCounter
	 * @param set the int to set it to
	 */
	void setShipPieceCounter(int set);
	/**
	 * @brief set the isFloating
	 * @param set the bool to set it to
	 */
	void setIsFloating(bool set);
	/**
	 * @brief set isShipHit 
	 * @param set the bool to set it to
	 */
	void setIsHitShip(bool set);

	/**
	 * @brief increase the shipRowEnd by 1
	 */
	void increaseShipRowEnd();
	/**
	 * @brief increase the shipPieceCounter by 1
	 */
	void increaseShipPieceCounter();
	/**
	 * @brief increase the hitToSinkCounter by 1
	 */
	void increaseHitToSinkCounter();



	/**
	 * @brief a random generator to set the alignNum, rowNum and colNum to random ints
	 */
	void setRandomPlacement();
	/**
	 * @brief a quick iterator for the ships row
	 */
	void nextRow();
	/**
	 * @brief Go over a col by 1
	 */
	void nextCol();


	 /**
	  * @brief an incrementor for current hits
	  */
	void increaseHits();

	/**
	 * @brief get a rand number
	 * @param amount the limit to the random number gen
	 */
	int randNum(int amount);

	
	
};