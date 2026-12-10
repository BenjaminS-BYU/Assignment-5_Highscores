#pragma once
#include "Board.h" // Includes "Ship.h"(Includes string, random)
#include <vector> 


/**
 * @brief Player will keep track of a lot of info like shots taken, name and others
 */
class Player {
private:
	//Strings
	std::string name = ""; //Players name
	std::string currentCoor = ""; // The coordinate of the hit saved as a string to just show to the user later

	//Ints
	int numOfShipsFloating = 0; // How many ships the player start
	int shipsPlaced = 0; // how many ships are placed 
	int shotRow = 0; // the row of the shot
	int shotCol = 0; // the column of the shot
	int hits = 0; // keep track of how many hits in total
	int misses = 0; // track of misses
	int shipsSunk = 0; // keep track of how many ships have sunk
	int shotsTakenCounter = 0; // track of ho wany shots in total
	int currentHighScore = 0; //The highscore to be saved to the high score file

	//Bools
	bool isHit = false; // track if hit or not
	bool noMoreShips = false; // track if have ships or not

	//Ships
	Ship carrier{5, "Carrier", 1}, battleship{4, "Battleship", 2}, 
		 cruiser{3, "Cruiser", 3}, submarine{3, "Submarine", 4}, 
		 destroyer{2, "Destroyer", 5}; //Initalizing all 5 ship's in the player class

	//Board
	Board playerBoard; // initialize a board for this player

	/**
	 * @brief A vector to hold all my ships 
	 * @details playerShips.at(0) = Carrier
	 * playerShips.at(1) = Battleship
	 * playerShips.at(2) = Cruiser
	 * playerShips.at(3) = Submarine
	 * playerShips.at(4) = Destroyer
	 */
	std::vector<Ship> playerShips = { carrier, battleship, cruiser, submarine, destroyer };
	/**
	 * @brief A vector to hold all the shots taken
	 */
	std::vector<std::string> shotsTaken = {};
	/**
	 * @brief A vector to hold all the highscores 
	 */
	std::vector<int> highScoresVector = {};
public:
	
	/* Player ctor */
	/**
	 * @brief A player is initialized with their name and number of ship, and how many ships placed
	 * @param n the name
	 * @param nShips number of ships a player can have set to 5
	 * @param sPlaced number of ships placed set to 0
	 */
	Player(std::string n, int nShips = 5, int sPlaced = 0) : name(n) {}

	// Accessors 
	/**
	 * @brief getter for coordinates
	 * @return currentCoor
	 */
	std::string getCurrentCoor() const;
	/**
	 * @brief get the shot's row
	 * @return the row
	 */
	int getShotRow() const;
	/**
	 * @brief get the shot's column
	 * @return shot col
	 */
	int getShotCol() const;
	/**
	 * @brief get the hit bool
	 * @return isHit 
	 */
	bool getIsHit() const;
	/**
	 * @brief getter for the size of the vector holding the ships
	 * @return the size of the vector 
	 */
	size_t getPlayerShipsSize() const;
	/**
	 * @brief getter for hits
	 * @return the amount of hits a player has gotten
	 */
	int getHits() const;
	/**
	 * @brief getter for how many shots have been made
	 * @return total amount of shots taken
	 */
	const int getShotsTakenCounter() const;
	/**
	 * @brief getter for misses
	 * @return the amount of misses
	 */
	int getMisses() const;
	/**
	* @brief just get how many ships are left in the vector 
	* @return the number of ships still floating
	*/
	int getNumOfShipsFloating() const;

	/**
	 * @brief Getter for the player name
	 * @return the name
	 */
	std::string getName() const;

	/**
	 * @brief getter for the currentHighScore  
	 * @return currentHighScore
	 */
	int getCurrentHighScore() const;



	// Mutators
	/**
	 * @brief setter for the coordinates 
	 * @param CC the Current Coordinate to assign to the players coordinates 
	 */
	void setCurrentCoor(std::string CC);
	/**
	 * @brief set the row of the shot
	 * @param row the row in question
	 */
	void setShotRow(int row);

	/**
	 * @brief set the column of the shot
	 * @param col the int for the column
	 */
	void setShotCol(int col);

	/**
	 * @brief set the status of getting hit
	 * @param hitStatus the bool value 
	 */
	void setIsHit(bool hitStatus);

	/**
	 * @brief A color setter for text 
	 * @param color the number value for the color
	 */
	void setColor(int color);

	/**
	 * @brief Setter for name
	 * @param n the string to change the player's name to
	 */
	void setName(std::string n);

	


	/**
	 * @brief decrement numOfShipsFloating
	 * @details used to keep track of how many ships are left floating
	 */
	void numOfShipsFloatingDown();
	/**
	 * @brief Removes a ship at the ship index given
	 * 0 = Carrier,
	 * 1 = Battleship,
	 * 2 = Cruiser,
	 * 3 = Submarine,
	 * 4 = Destroyer,
	 *
	 * @param name the string of the ship's name to remove
	 */
	void removeShip(std::string name);




	/**
	* @brief increase the amount of misses by 1
	*/
	void increaseMisses();

	/**
	 * @brief increase the counter of shots by 1
	 */
	void counterUp();

	

	/**
	 * @brief make a board for the player with " . " as the board's char
	 */
	void makeBoard(std::string boardChar = " . ");

	/**
	 * @brief Display the board made from the player's grid
	 */
	void displayBoard();

	/**
	 * @brief just to help me see the ships name and size in the vector
	 * @param c to choose if you want just the names or just the sizes, nothing if you want both
	 */
	void getAllShips(std::string c = "") const;

	


	/**
	 * @brief a quick way to start a game with player's board made, ask for a new name and place the ship's down randomly  
	 */
	void quick();


	/**
	 * @brief Removes a ship at the ship index given
	 * 0 = Carrier,
	 * 1 = Battleship,
	 * 2 = Cruiser,
	 * 3 = Submarine,
	 * 4 = Destroyer,
	 * 
	 * @param name the string of the ship's name to remove
	 */
	void removeShip(std::string name);

	/**
	 * @brief houses the options for a player's turn
	 * @details calls these functions: displayShots();
	 * shoot();
	 * increaseShipHitCounters();
	 */
	void turn();

	/**
	 * @brief allows the player to shoot a shot
	 * @details askes the user for a coordinate and then checks to see 
	 * if A ship was shot or not
	 */
	void shoot();

	/**
	 * @brief a bool to check if the coordinates given is good 
	 * @return true if good, false if not
	 */
	bool coorIsGood();

	/**
	 * @brief turns the char given into its corresponding int
	 * @param row the char given
	 * @param roNum the int changed 
	 * @return return true if the conversion was successful
	 */
	bool charToRowNumPlayer(char row, int& roNum);


	/**
	 * @brief check the shot given to see if it hit a ship or not
	 * @param b the board given as a reference to check
	 * @param alShot ato check if a ship was already shot or not
	 * @return true if a hit was successful 
	 * @details Claude helped me figure out how to get the array in board to Player by reference
	 */
	bool checkShot(std::string (&b)[11][11], bool& alShot);

	

	/**
	 * @brief ask if the user wants to save the shots of this game
	 * @return true if yes
	 */
	bool saveGameAsk();

	/**
	 * @brief saves the shots taken into the shots.txt file
	 */
	void saveShots();

	/**
	 * @brief a function to increase hits on a specific ship
	 * @param c the int given to determine which ship was hit 
	 (1 on the board means Currier)
	 */
	void hitShip(const int c);

	/**
	 * @brief Add to the ships sunk counter in Player
	 */
	void shipSunkCountUp();

	/**
	 * @brief increase the total hits by a player
	 */
	void increaseHits();

	/**
	 * @brief Decrease the counter if we are out of sync
	 */
	void decCounter();

	/**
	 * @brief displays the current shots taken, hits, misses, accuracy 
	 */
	void displayShots();
	
	/**
	 * @brief Have a random generator place numbers into certain functions to place ships on the player's board
	 */
	void placeShipsRandom();

	/**
	 * @brief Increase the numOfShipsFloating member
	 */
	void increaseShipsFloating();

	/**
	 * @brief A function to house the high score functions
	 * @see calHS()
	 * @see addHSToFile()
	 * @see getHSFromFile()
	 * @see displayHighScore()
	 */
	void highScore();

	/**
	 * @brief How many hits it takes to sink a ship once it is hit
	 */
	void increaseShipHitCounters();

	/**
	 * @brief Calculate the highscore for the current game
	 * @details take the hits which will be 17*1000 so we don't need decimals and divide 
	 * that by the total amount of shots taken, This way we can calculate the 
	 * accuracy of the player's shots. This will be the highscore 
	 */
	void calHS();

	/**
	 * @brief Get all the previous saved high scores
	 */
	void getHSFromFile(); 

	/**
	 * @brief add the current games high score to the save file
	 */
	void addHSToFile() const; 

	/**
	 * @brief Tells the player what their accuracy is
	 */
	void displayHighScore() const; 

	/**
	 * @brief take the vector that has all the highscores and sort it from highest to lowest 
	 */
	void sortHighScores();

	/**
	 * @brief Outputs the vector holding the high scores
	 */
	void displayHighScoresVector() const;

	/**
	 * @brief a simple function to change the player's name
	 */
	void changeName();
	};