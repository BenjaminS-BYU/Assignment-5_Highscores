#include "Board.h" // Includes string
#include <iostream> // cout and such
#include <format> // to make cout easier to write 
#include <windows.h> // for colors! Claude helped me find this, only works on windows 

/// Board functions

void Board::makeEmptyBoard(std::string boardChar) {
	std::string alpha[11] = { "   ", " A ", " B ", " C ", " D ", " E ", " F ", " G ", " H ", " I ", " J " };
	for (int i = 0; i < size; i++) {
		board[i][0] = alpha[i];
		for (int j = 0; j < size - 1; j++) {
			bool digitHere = false;
			if (i == 0) { // else if the current row is 0, make it numbers 1-10 for the top row
				board[i][j + 1] = std::format(" {} ", j + 1);
			}
			else { /// make empty grid with ' . ' or a char you specify
				board[i][j + 1] = boardChar;
			}
		}
	}
	return;
}

void Board::drawBoard() {
	for (int i = 0; i < size; i++) { /// rows
		for (int j = 0; j < size; j++) { /// columns 
			if (board[i][j] == " B " && j != 0) {
				setColor(10); std::cout << board[i][j];
				setColor(15);
			}
			else if (board[i][j] == " X ") {
				setColor(12); std::cout << board[i][j];
				setColor(15);
			}
			else {
				std::cout << board[i][j]; /// show the screen what's there
			}
		}
		std::cout << std::endl; /// format new line
	}
	return;
}

void Board::setColor(int color) {
	// again Claude helped me with making this color function
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


void Board::setBoardRow(int currentBoardRow) {
	boardRow = currentBoardRow;
	return;
}
int Board::getBoardRow() const {
	return boardRow;
}

void Board::setBoardCol(int currentBoardCol) {
	boardCol = currentBoardCol;
	return;
}
int Board::getBoardCol() const{
	return boardCol;
}

void Board::setBoardChar(std::string c) {
	boardChar = c;
}

std::string Board::getBoardChar() const{
	return boardChar;
}

int Board::getBoardSize() const{
	return size;
}
bool Board::getDigitHere() const {
	return digitHere;
}
bool Board::getShipOOB() const {
	return shipOutOfBounds;
}

void Board::setDigitHere(bool dH) {
	digitHere = dH;
	return;
}
void Board::setShipOOB(bool shipOOB) {
	shipOutOfBounds = shipOOB;
	return;
}


void Board::setHit(int row, int col, bool hitStatus) {
	// Check the hit status, if true change the char to a B, if not X
	if (hitStatus) {
		std::cout << "\nHit!\n";
		board[row][col] = " B ";
	}
	else {
		std::cout << "\nMiss!\n";
		board[row][col] = " X ";
	}
	return;
}


bool Board::canPlace(Ship& curShip) {
	/// make the grid with ships
	zeroBoardRC();
	setShipOOB(false); /// ships isn't out of bounds yet
	setDigitHere(false); /// initialize the digit here to false because we haven't seen a digit yet while setting the ships down, do this here so each row can be checked anew
	for (int bRow = 0; bRow < size; bRow++) { /// iterate over the rows
		setBoardRow(bRow);
		board[bRow][0] = alpha[bRow]; /// make the first column char be what is in string alpha
		for (int bCol = 0; bCol < size; bCol++) { /// iterate over the columns
			setBoardCol(bCol);
			if (bRow == 0) { // if the current row is 0, make it numbers 1-10 for the top row
				board[bRow][bCol + 1] = std::format(" {} ", bCol + 1); /// Make row one start at 1 and don't print over the first row of letters
			}
			else if (curShip.getShipPieceCounter() < curShip.getShipSize()) { // check if we've already placed the ship down
				if (getBoardRow() == curShip.getRowNum() && getBoardCol() == curShip.getColNum()) {
					if (curShip.getAlignNum() == 1) {
						horizontalAlignment(curShip); /// Set the ships here
					}
					else if (curShip.getAlignNum() == 2) { /// Set the ships here
						verticalAlignment(curShip);
					}
				}
				if (getShipOOB() || getDigitHere()) { /// If the ship reached out of the bounds of the board's size 
					return false; /// The board ship wasn't placed
				}
			}
			else {
				board[getBoardRow()][getBoardCol() + 1] = board[getBoardRow()][getBoardCol() + 1];
			}
		}
	}
	return true; /// after all the checking, return true, ship was placed
}

bool Board::isSpotGood(int boardRow, int boardCol) {
	for (char c : board[boardRow][boardCol]) { /// For the string that shows up, iterate over its chars
		if (isdigit(static_cast<unsigned char>(c))) { /// if the char is a positive digit
			setDigitHere(true);
			return false;
		} /// else if its just ' * ' then continue
		else {
			continue;
		}
	}
	return true;
}


void Board::horizontalAlignment(Ship& curShip) {
	//Check the columns in the row that the ship is going to be placed first
	if (!curShip.getRowIsChecked()) {
		int curCol = getBoardCol();
		for (int i = 0; i <= curShip.getShipSize(); i++) {
			if (isSpotGood(getBoardRow(), curCol)) {
				curCol++;
			}
			else {
				curShip.setIsFloating(false);
				setDigitHere(true);
				return;
			}
		}
		curShip.setRowIsChecked(true);
	}
	//Start placing down ships 
	if (!getDigitHere() && !getShipOOB()) {
		board[getBoardRow()][getBoardCol()] = std::format(" {} ", curShip.getPieceNum());
		//std::cout << "\Ship Piece Placed: " << board[getBoardRow()][getBoardCol()] << " at Row: " << getBoardRow() << " Col: " << getBoardCol() << std::endl;
		curShip.nextCol();
		curShip.increaseShipPieceCounter();
	}
	return;
}

void Board::verticalAlignment(Ship& curShip) {
	// Check if the column the ship is being placed in has been checked already
	if (!curShip.getColIsChecked() && (curShip.getRowNum() + curShip.getShipSize()) < size) {
		// if we haven't checked the column
		int curRow = getBoardRow(); // set the column to the row we are in and keep going down from this row 
		for (int i = 0; i <= curShip.getShipSize(); i++) {
			if (isSpotGood(curRow, getBoardCol())) {
				curRow++; // as each spot is good to place, keep checking
			}
			else { // Else there is a digit, so return
				curShip.setIsFloating(false);
				setDigitHere(true);
				return;
			}
		}
		curShip.setColIsChecked(true); // once done, check off that we have done this
	}
	if (!getDigitHere() && !getShipOOB()) { // since we checked the column in each row, start placing them 
		board[getBoardRow()][getBoardCol()] = std::format(" {} ", curShip.getPieceNum());
		//std::cout << "\Ship Piece Placed: " << board[getBoardRow()][getBoardCol()] << " at Row: " << getBoardRow() << " Col: " << getBoardCol() << std::endl;
		//std::cout << board[getBoardRow()][getBoardCol()];
		curShip.nextRow(); // move the row over to place them on the next row
		curShip.increaseShipPieceCounter();
	}
	return;
}

void Board::zeroBoardRC() {
	boardCol = 0;
	boardRow = 0;
	return;
}

void Board::increaseBoardCol() {
	boardCol++;
	return;
}