#include "Player.h" // Includes: "Board.h"(Includes string), "Ship.h"(Includes string), and <vector> 
#include <format> // format my cout
#include <iostream> // cout and cin 
#include <fstream> // for files
#include <windows.h> // for colors! Claude helped me find this, only works on windows 
#include <cmath>
#include <chrono>
#include <iomanip>
#include <ctime>


/// Player functions

void Player::setCurrentCoor(std::string CC) {
	currentCoor = CC;
	return;
}

std::string Player::getCurrentCoor() const {
	return currentCoor;
}

void Player::makeBoard(std::string boardChar) {
	playerBoard.makeEmptyBoard(boardChar);
	return;
}

void Player::displayBoard() {
	playerBoard.drawBoard();
	return;
}

int Player::getNumOfShipsFloating() const{
	return numOfShipsFloating;
}


void Player::numOfShipsStartDown() {
	numOfShipsFloating--;
}

void Player::counterUp() {
	shotsTakenCounter++;
	return;
}

const int Player::getShotsTakenCounter() const {
	return shotsTakenCounter;
}

void Player::setColor(int color) {
	// again Claude helped me with making this color function
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


void Player::getAllShips(std::string c) const {
	if (getNumOfShipsFloating() > 0) { // if the number of ships is greater than 0
		if (c == "name") { // if you just want the names
			std::cout << "\nShips Left " << playerShips.size() << ": ";
		}
		else if (c == "size") { // or the ship size
			std::cout << "\nShips Size: ";
		}
		else { // else you want both
			std::cout << "\nShips left " << playerShips.size() << ":\nName and (Size): \n";
		}
		for (Ship ship : playerShips) { // iterate through the vector and display the ship info
			if (c == "name") {
				std::cout << ship.getName() << " ";
			}
			else if (c == "size") {
				std::cout << ship.getShipSize() << " ";
			}
			else {
				std::cout << ship.getName() << " (" << ship.getShipSize() << ")" << " ";
			}
		}
		std::cout << std::endl;
	}
	else {
		std::cout << "\nNo ships to show\n";
	}
	return;
}

void Player::popShip() {
	playerShips.pop_back();
	return;
}


void Player::quick() {
	placeShipsRandom(); 
	displayBoard();
	std::string saveGameOrNot = "";
	bool validInput = false;
	do{
		// A but here where if you start a new game immediately after finishing one some info gets lost
		std::cout << "Would you like to start a new game(Y) or load from previous game shots from file(N)? : ";
		std::getline(std::cin, saveGameOrNot);
		for (char c : saveGameOrNot) {
			if (toupper(c) != 'Y' && toupper(c) != 'N') {
				validInput = false;
				continue;
			}
			else if (toupper(c) == 'Y') {
				validInput = true;
				std::ofstream saveFile("shots.txt");
				if (saveFile.fail()) { /// if we couldn't open, just return
					std::cout << "Can't open file";
					return;
				}
				saveFile.close();
				return;
			}
			else if (toupper(c) == 'N') {
				validInput = true;
				return;
			}
		}
		if (!validInput) {
			std::cout << std::format("\n'{}' is invalid input.\n", saveGameOrNot);
		}
	} while (!validInput);
}

void Player::removeShip(std::string name) {
	int shipIndex = 0;
	for (Ship& ship : playerShips) { // iterate through the ship vector and find the ship with the same name
		if (name == ship.getName()) {
			playerShips.erase(playerShips.begin() + shipIndex); // remove it from the vector
			return;
		}
		else {
			shipIndex++; // move on to the next one
		}
	}
	return;
}


void Player::turn() {
	displayShots();
	shoot();
	increaseShipHitCounters();
	return;
}

void Player::shoot() {
	// get shot info to set off to set hit 
	bool goodCoor = false;
	do {
		std::cout << "\nChoose Row(A - J) and Column(1 - 10) to shoot (ex. A5): ";
		goodCoor = coorIsGood();
	} while (!goodCoor);
	setIsHit(checkShot(playerBoard.board));
	if (getIsHit()) { // if the hit is true 
		increaseHits(); // increase player hits
		setCurrentCoor(getCurrentCoor() + " - Hit"); // make the users input the coordinates to put in the shots.txt file
		shotsTaken.push_back(getCurrentCoor());// add to the save vector 
	}
	else { // do the same for misses but add Miss
		increaseMisses();
		setCurrentCoor(getCurrentCoor() + " - Miss");
		shotsTaken.push_back(getCurrentCoor());
	}
	return;
}


bool Player::coorIsGood() {
	char alpha[11] = { 'A','B','C','D','E','F','G','H','I','J' }, row, capLetter = '\0'; /// Initializes an array with A-J
	std::string coordinates = "", ten = ""; /// String to iterate over and ten to account for 10
	bool charHere = false, numHere = false; /// Check for char and number
	int numCounter = 0, alphaCounter = 0, col, rowNum;
	std::getline(std::cin, coordinates); /// Set the input to the string
	if (coordinates.empty()) { /// check for nothing
		return false; /// return if the string is empty
	}
	for (char c : coordinates) { /// iterate over its chars
		if (isspace(c)) { /// if its's a space, continue
			continue;
		}
		else if (isalpha(c)) { /// Check for a char
			alphaCounter++;
			capLetter = toupper(c);
			if (alphaCounter == 1) {
				row = c; /// Set it to the row char
				charHere = true; /// Its here
			}
			else { /// If there are multiple characters 
				std::cout << "\nRemove extra letters\n\n";
				charHere = false;
				break;
			}
		}
		else if (isdigit(c)) { /// Check for an digit
			numCounter++;
			if (numCounter == 1 && alphaCounter == 1) {
				col = c - '0'; /// set it to col
				ten += c;
			}
			else if (numCounter == 2 && alphaCounter == 1) {
				ten += c;
				col = stoi(ten);
			}
			else {
				continue;
			}
			numHere = true; /// Its here too!
		}
		else { // if the char has anything else in it, get out
			charHere = false;
			numHere = false;
			break;
		}
	}
	if (charHere && numHere && col > 0 && col < 11) { // If the char and num are here and the num is between 0-10
		if (charToRowNumPlayer(row, rowNum)) { /// check that the char is in the char array alpha
			coordinates = capLetter + std::to_string(col);
			setShotRow(rowNum);
			setShotCol(col);
			counterUp();
			setCurrentCoor(coordinates);
			return true; /// this should be good, return true
		}
	}
	std::cout << "\n**********************\n";
	std::cout << std::format("'{}' is Invalid Input.\n", coordinates);
	std::cout << "**********************\n\n";
	return false; 
}

bool Player::charToRowNumPlayer(char row, int& numRow) {
	if (isdigit(row)) {
		return false;
	}
	switch (toupper(row)) { /// A-J = 1-10
	case 'A':
		numRow = 1;
		break;
	case 'B':
		numRow = 2;
		break;
	case 'C':
		numRow = 3;
		break;
	case 'D':
		numRow = 4;
		break;
	case 'E':
		numRow = 5;
		break;
	case 'F':
		numRow = 6;
		break;
	case 'G':
		numRow = 7;
		break;
	case 'H':
		numRow = 8;
		break;
	case 'I':
		numRow = 9;
		break;
	case 'J':
		numRow = 10;
		break;
	default: /// anything else is not valid
		return false;
	}
	return true; /// return true
}

bool Player::checkShot(std::string(&b)[11][11]) {
	int size = playerBoard.getBoardSize();
	for (int boardRow = 0; boardRow < size; boardRow++) {
		for (int boardCol = 0; boardCol < size; boardCol++) {
			if (getShotCol() == boardCol && getShotRow() == boardRow) {
				for (char c : b[boardRow][boardCol]) { /// For the string that shows up, iterate over its chars
					if (isdigit(static_cast<unsigned char>(c))) { /// if the char is a positive digit
						hitShip(c - '0');
						b[boardRow][boardCol] = " - ";
						return true;
					} /// else if its just a space then continue
					else if (isspace(static_cast<unsigned char>(c))) {
						continue;
					}
					else if (c == '.') {
						b[boardRow][boardCol] = " * ";
					}
					else {
						if (c == '-') {
							std::cout << "\nAlready Hit here\n";
							decHits();
							return true;
						}
						else {
							if (c == '*') {
								std::cout << "\nAlready Shot here\n";
							}
							return false;
						}
					}
				}				
			}
		}
	}
	return false;
}

void Player::setShotRow(int row) {
	shotRow = row;
	return;
}

void Player::setShotCol(int col) {
	shotCol = col;
	return;
}

int Player::getShotCol() const {
	return shotCol;
}

//void Player::loadShips() {
//	std::ifstream loadFile("load.txt");
//	if (loadFile.fail()) {
//		std::cout << "\nInput file could not open\n";
//		return;
//	}
//	while (!loadFile.eof()) { /// while it isn't the end of the file
//		for (int i = 0; i < board.getBoardSize(); i++) { /// iterate over its rows
//			for (int j = 0; j < board.getBoardSize(); j++) { /// Its columns
//				std::string line, addElement; /// make line and addElement strings
//				getline(loadFile, line); /// iterate over line's chars
//				for (char c : line) {
//					addElement += c;
//					if (addElement.size() == 3) {
//						board.board[i][j] = addElement; /// add the three values to the grid ex. " 1 " with spaces as two elements 
//						j++; /// move to the next column
//						addElement = ""; /// empty out the element
//						continue;
//					}
//				}
//			}
//		}
//
//	}
//	loadFile.close();
//}

bool Player::saveShotsAsk() {
	std::string saveShots; //a string to parse through that the user types
	bool validInput = true;
	displayShots();
	do {
		std::cout << "\nWould you like to save your shots? (Y/N): ";
		std::getline(std::cin, saveShots);
		for (char c : saveShots) {
			if (toupper(c) != 'Y' && toupper(c) != 'N') {
				validInput = false;
				continue;
			}
			else if (toupper(c) == 'Y') {
				validInput = true;
				return true;
			}
			else if (toupper(c) == 'N') {
				validInput = true;
				return false;
			}
		}
		if (!validInput) {
			std::cout << std::format("\n'{}' is invalid input.\n", saveShots);
		}
	} while (!validInput);
	return true;
}
void Player::saveShots() {
	std::ofstream saveFile("shots.txt", std::ios::app);
	if (saveFile.fail()) { /// if we couldn't open, just return
		std::cout << "Can't open file";
		return;
	}
	// save to the file the total shots followed by shots taken if they are hit or miss
	saveFile << std::format("\nTotal Shots = '{}'\n", getShotsTakenCounter());
	saveFile << std::format("Hits        = '{}'\n", getHits());
	saveFile << std::format("Misses      = '{}'\n\n", getMisses());
	// save to file
	for (int i = 0; i < shotsTaken.size(); i++) {
		saveFile << shotsTaken.at(i);
		saveFile << std::endl;
		// save to file
	}
	saveFile.close();
	std::cout << "\nSaved to 'shots.txt' file\n";
	return;
}

void Player::displayShots() {
	setColor(14); std::cout << std::format("\nTotal Shots = {}\n", getShotsTakenCounter());
	setColor(10); std::cout << std::format("Hits        = {}\n", getHits());
	setColor(12); std::cout << std::format("Misses      = {}\n\n", getMisses());
	setColor(15);
	for (int i = 0; i < shotsTaken.size(); i++) {
		std::cout << "(" << shotsTaken.at(i) << ") ";
	}
	std::cout << std::endl;
	return;
}

void Player::setIsHit(bool hitStatus) {
	isHit = hitStatus;
	return;
}

bool Player::getIsHit() const{
	return isHit;
}
int Player::getShotRow() const {
	return shotRow;
}


void Player::hitShip(const int c) {
	//Find the ship to hit and increase its hit counter
	for (Ship& ship : playerShips) {
		if (ship.getPieceNum() == c && ship.getIsFloating()) {
			ship.increaseHits();
			ship.setIsHitShip(true);
			// If counter is greater than or equal to their total ship size, then let then sink
			if (ship.getAmountOfHits() >= ship.getShipSize()) {
				ship.setIsFloating(false);
				/*{
				\x1B[2J is the ESC character followed by[2J, which erases the entire screen
				(the "Erase in Display" command, with parameter 2 meaning "everything"). \x1B[H moves the cursor to the
				home position(row 1, column 1, top - left).
				}*/
				std::cout << "\x1B[2J\x1B[H"; 
				std::cout << "\n" << ship.getName() << " Has sunk in " << ship.getHitToSink() + 1 << " shots!\n";
				ship.setIsFloating(false); // Sink the ship
				numOfShipsStartDown();
				removeShip(ship.getName());// Take it out of player ships vector 
				getAllShips("name");
			}
		}
	}
	return;
}

void Player::shipSunkCountUp() {
	shipsSunk++;
	return;
}


size_t Player::getPlayerShipsSize() const {
	return playerShips.size();
}

void Player::increaseHits() {
	hits++;
	return;
}

void Player::decHits() {
	hits--;
	return;
}

void Player::decCounter() {
	shotsTakenCounter--;
	return;
}

void Player::decMisses() {
	misses--;
	return;
}

void Player::placeShipsRandom() {
	for (Ship& ship : playerShips) {
		do {
			ship.setRandomPlacement();
			ship.setIsFloating(playerBoard.canPlace(ship));
			if (ship.getIsFloating()) {
				increaseShipsFloating();
			}
		} while (!ship.getIsFloating());
	}
return;
}

void Player::increaseShipsFloating() {
	numOfShipsFloating++;
	return;
}

void Player::highScore() {
	std::cout << std::format("\nSunk the ships in {} shots with {} hits and {} misses\n", getShotsTakenCounter(), getHits(), getMisses());
	calHS();
	addHSToFile(); // add the current highscore to the file
	getHSFromFile();
	displayHighScore(); // display the highscores
	return;
}

void Player::calHS() {
	if (shotsTakenCounter == 0) {
		return;
	}
	currentHighScore = ((hits * 1000) / shotsTakenCounter); // 17 hits * 1000 = 17000/17 = 1000 = 100% accuracy do this to avoid decimals 
	// 17*1000 = 17000/83 = 204 accuracy, worst
	return;
}

void Player::getHSFromFile() {
	std::ifstream loadFile("highScores.txt");
	if (loadFile.fail()) {
		std::cout << "\nInput file could not open\n";
		return;
	}
	int hs = 0;
	while (!loadFile.eof()) { /// while it isn't the end of the file
		loadFile >> hs;
		highScoresVector.push_back(hs);
	}
	sortHighScores();
	loadFile.close();
	return;
}

void Player::sortHighScores() {
	if (highScoresVector.size() > 1) {
		std::sort(highScoresVector.begin(), highScoresVector.end(), std::greater<>());
	}
	return;
}

void Player::addHSToFile(){
	//// Get current time
	//auto now = std::chrono::system_clock::now();
	//std::time_t now_time = std::chrono::system_clock::to_time_t(now);
	std::ofstream saveFile("highScores.txt", std::ios::app);
	if (saveFile.fail()) { /// if we couldn't open, just return
		std::cout << "Can't open file";
		return;
	}
	saveFile << "\n" << currentHighScore;
	saveFile.close();
	return;
}
void Player::displayHighScore() const{
	std::cout << std::format("\nYou shot with {}% accuracy", currentHighScore/10);
	std::cout << "\nPrevious High scores:\n";
	displayHighScoresVector();
	return;
}

void Player::displayHighScoresVector() const {
	if (highScoresVector.size() == 0) {
		std::cout << "\nNo high scores recorded\n";
		return;
	}
	if (highScoresVector.size() < 10) {
		for (int i = 0; i < highScoresVector.size(); i++) { // Show only 10 of the best scores
			std::cout << i + 1 << ": " << (highScoresVector.at(i) / 10) << "%" << std::endl;
		}
	}
	std::cout << "\nTop Ten scores:\n";
	for (int i = 0; i < 10; i++) { // Show only 10 of the best scores
		std::cout << i + 1 << ": " << (highScoresVector.at(i)/10) << "%" << std::endl;
	}
	return;
}

void Player::increaseShipHitCounters() {
	for (Ship& ship : playerShips) {
		if (ship.getIsHitShip() && ship.getIsFloating()) {
			ship.increaseHitToSinkCounter();
		}
	}
	return;
}

int Player::getHits() const {
	return hits;
}

void Player::increaseMisses() {
	misses++;
	return;
}

int Player::getMisses() const {
	return misses;
}

void Player::setName(std::string n) {
	name = n;
	return;
}

std::string Player::getName() const {
	return name;
}