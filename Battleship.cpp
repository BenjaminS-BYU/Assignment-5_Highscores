#include "Battleship.h" // Includes "Player.h"(<vector>, "Board.h"(Includes <fstream>, "Ship.h"(Includes <string>, <random>)))
#include <iostream> 
#include <format>
#include <fstream> // for files

void Battleship::runGame() {
	player1.quick();
	if (player1.getPlayerShipsSize() == 5) {
		clearScreen(); // Moves the console log up so the screen looks nice
		emptyBoard.makeEmptyBoard(" . "); // make the empty board to show shots taken
		player1.getAllShips();
		while (player1.getPlayerShipsSize() > 0) { // as long as the player has ships floating
			emptyBoard.drawBoard(); // show the empty board for shooting
			std::cout << format("\nCurrently Playing: {}\n", player1.getName());
			player1.turn(); // have the player shoot
			// set that shot on the board
			emptyBoard.setHit(player1.getShotRow(), player1.getShotCol(), player1.getIsHit());
		}
	}  // ask if the user wants to go again
	endState(); // show the end state of the game
	return;
}

void Battleship::endState() {
	clearScreen();
	std::cout << std::format("\nSunk the ships in {} shots with {} hits and {} misses\n", player1.getShotsTakenCounter(), player1.getHits(), player1.getMisses());
	emptyBoard.drawBoard();
	if (player1.getPlayerShipsSize() == 0) { // if there are no ships
		std::cout << "\nYou have Sunk all the ships!\n";
		player1.displayHighScore(); // display the highscores
	}
	else {
		// I assert this wont happen because there isn't a way to get out of shooting till ships are gone
		player1.getAllShips(); // show how many ships are left
	}
	if (player1.saveGameAsk()) { // ask if the user wants to save the game
		player1.highScore();
		player1.saveShots();
		saveBoard(); // after everything, save the board that was used to show shots
	}
	else {
		player1.getHSFromFile(); // take all the scores from the file to the vector
		player1.displayHighScore(); // display the highscores
	}
	std::string i = "";
	std::cout << "\nPress enter to see the leader board...\n";
	std::getline(std::cin, i);
	player1.displayHighScoresVector();
	askToSeeHS();
	return;
}

void Battleship::askToSeeHS() {
	bool go = false; // control bool
	do {
		std::string cString = ""; // user's input
		std::cout << "\nWould you like to see the High Score's info? (Y/N): ";
		getline(std::cin, cString);
		if (cString == "Y" || cString == "y") { // check if the whole string is just Y or y
			seeHS(); // show the highScores file
		}
		else if (cString == "N" || cString == "n"){
			break;
		}
		else {
			std::cout << "\nNot a valid Input\n";
			go = true;
		}
	} while (go == true);
	return;
}

void Battleship::seeHS() {
	int i = 1;
	clearScreen();
	std::ifstream outputFile("shots.txt");
	if (outputFile.fail()) { /// if we couldn't open, just return
		std::cout << "Can't open file";
		return;
	}
	/*
	* While the file is open, grab the line, find the ':'
	* print what comes after (the player's name)
	* then find the '.' and show the data after that
	*/
	while (!outputFile.eof()) {
		std::string line = "";
		getline(outputFile, line);
		for (char c : line) {
			if (c == ':') {
				if (!line.empty()) {
					line.erase(0, 1); // Start at index 0, remove 1 character for the '.'
				}
				std::cout << std::endl;
				setColor(i); std::cout << line << std::endl;
				i++; // Picks the next color to show
				if (i > 15) { 
					i = 1;
				}
				else if (i == 7) {
					i = 8;
				}
				setColor(7);
			}
			else if (c == '.') {
				if (!line.empty()) {
					line.erase(0, 1); // Start at index 0, remove 1 character for the '.'
				}
				std::cout << line << std::endl;
				continue;
			}
		}
	}
	outputFile.close();
	return;
}

bool Battleship::getRunning() const {
	return running;
}

void Battleship::setRunning(bool s) {
	running = s;
	return;
}


void Battleship::clearScreen() {
	/**
	* \x1B (Escape Character). Tells the terminal that the characters immediately following it are a control command rather than standard text to print.
	* [2J (Erase Display). Clears the entire visible screen.
	* [H (Cursor Home). Moves the cursor back to row 1, column 1 (the top-left corner) so your next output starts at the top
	* Cons: requires terminal that supports ANSI; older Windows console (pre-10) may not support it by default.
	*/
	std::cout << "\x1B[2J\x1B[H";
	return;
}


void Battleship::loadBoard() {
	std::ifstream loadFile("shotsBoard.txt");
	if (loadFile.fail()) {
		std::cout << "\nInput file could not open\n";
		return;
	}
	while (!loadFile.eof()) { /// while it isn't the end of the file
		for (int i = 0; i < emptyBoard.getBoardSize(); i++) { /// iterate over its rows
			for (int j = 0; j < emptyBoard.getBoardSize(); j++) { /// Its columns
				std::string line, addElement; /// make line and addElement strings
				getline(loadFile, line); /// iterate over line's chars
				for (char c : line) {
					addElement += c;
					if (addElement.size() == 3) {
						emptyBoard.board[i][j] = addElement; /// add the three values to the grid ex. " 1 " with spaces as two elements 
						j++; /// move to the next column
						addElement = ""; /// empty out the element
						continue;
					}
				}
			}
		}
	}
	loadFile.close();
}
void Battleship::saveBoard() {
	std::ofstream saveFile("shotsBoard.txt");
	int size = emptyBoard.getBoardSize();
	bool fileNameGood = false;
	if (saveFile.fail()) { /// if we couldn't open, just return
		std::cout << "Can't open file";
		return;
	}
	std::string addElement = "";
	for (int i = 0; i < size; i++) { /// rows
		for (int j = 0; j < size; j++) { /// columns 
			for (char c : emptyBoard.board[i][j]) {
				addElement += c;
				if (addElement.size() == 3) {
					saveFile << addElement;
					addElement = ""; /// empty out the element
					continue;
				}
			}
		}
		saveFile << std::endl;
	}
	saveFile.close();
	return;
}
