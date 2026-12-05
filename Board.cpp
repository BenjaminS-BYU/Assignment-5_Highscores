#include "Board.h" // Includes string
#include <iostream> // cout and such
#include <format> // to make cout easier to write 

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

const void Board::drawBoard() const {
	for (int i = 0; i < size; i++) { /// rows
		for (int j = 0; j < size; j++) { /// columns 
			std::cout << board[i][j]; /// show the screen what's there
		}
		std::cout << std::endl; /// format new line
	}
	return;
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
	zeroBoardRC();
	/// make the grid with ships
	std::string alpha[11] = { "   ", " A ", " B ", " C ", " D ", " E ", " F ", " G ", " H ", " I ", " J " }; /// initalize the row of letters with spaces and an empty space for the top left corrner
	setShipOOB(false); /// ships isn't out of bounds yet
	for (int bRow = 0; bRow < size; bRow++) { /// iterate over the rows
		setBoardRow(bRow);
		board[bRow][0] = alpha[bRow]; /// make the first column char be what is in string alpha
		for (int bCol = 0; bCol < size; bCol++) { /// iterate over the columns
			setBoardCol(bCol);
			setDigitHere(false); /// initialize the digit here to false because we haven't seen a digit yet while setting the ships down, do this here so each row can be checked anew
			if (bRow == 0) { // if the current row is 0, make it numbers 1-10 for the top row
				board[bRow][bCol + 1] = std::format(" {} ", bCol + 1); /// Make row one start at 1 and don't print over the first row of letters
			}
			else if (curShip.getAlignNum() == 1) {
				horizontalAlignment(curShip); /// Set the ships here
				if (getDigitHere()) { /// if there is a digit
					return false; /// get out of here with the board not being made
				}
				bCol = getBoardCol();
			}
			else if (curShip.getAlignNum() == 2) { /// Set the ships here
				verticalAlignment(curShip);
				if (getDigitHere()) {
					return false;
				}
			}
			if (getShipOOB() || getDigitHere()) { /// If the ship reached out of the bounds of the board's size 
				return false; /// The board ship wasn't placed
			}
		}
	}
	return true; /// after all the checking, return true, ship was placed
}

bool Board::isSpotGood(int boardRow, int boardCol) {
	for (char c : board[boardRow][boardCol]) { /// For the string that shows up, iterate over its chars
		if (isdigit(static_cast<unsigned char>(c))) { /// if the char is a positive digit
			setDigitHere(true);
			return true;
		} /// else if its just a space in ' * ' then continue
		else if (isspace(static_cast<unsigned char>(c))) {
			continue;
		}
	}
	return false;
}


void Board::horizontalAlignment(Ship& curShip) {
	if (getBoardRow() == curShip.getRowNum() && getBoardCol() == curShip.getColNum()) { /// once the ship's row and col line up with the current board place
		/// make the current spot equal the boardCol[][here] so we can check first
		if (getBoardCol() < size) { /// as long as the boardCol doesn't go out of bounds
			int currentColSpot = getBoardCol();
			while (curShip.getShipPieceCounter() != curShip.getShipSize()) { /// iterate over the current row to check first
				if (currentColSpot >= size) {
					setShipOOB(true);
					return;
				}
				/// Call the checkShipSpot function to make sure the spot is good while iterating over the column in the same row
				isSpotGood(getBoardCol(), currentColSpot);
				if (getDigitHere()) { /// if a digit is there, leave the function
					return;
				}
				currentColSpot++;
				curShip.increaseShipPieceCounter();
			} /// end of while loop
			if (!getDigitHere()) { /// once done checking, see if there was a digit
				for (int i = 0; i < curShip.getShipSize(); i++) {
					/// if not, set the ship piece 
					board[getBoardRow()][getBoardCol()] = std::format(" {} ", curShip.getPieceNum());
					increaseBoardCol();
				}
				setBoardCol(currentColSpot);
				return;
			}
			else { /// else there is a digit, and return
				boardCol = getBoardCol();
				return;
			}
		}
		else { /// boardCol is too big
			setShipOOB(true);
			return;
		}
	}
	else { /// If the board element isn't for the ship, copy whatever is already there
		board[getBoardRow()][getBoardCol() + 1] = board[getBoardRow()][getBoardCol() + 1];
	}
	return; /// Safety return
}

void Board::verticalAlignment(Ship& curShip) {
	if (getBoardRow() == curShip.getRowNum() && getBoardCol() == curShip.getColNum()) { /// Check if they are the same spot as the current board spot 
		if (getBoardRow() < size) { /// as long as we are not out of bounds of the board
			if (curShip.getShipPieceCounter() < curShip.getShipSize()) { /// and we haven't check all ship pieces 
				curShip.setEndRowSpot(getBoardRow()); /// make a variable to show the end of the ships spot
				for (int checkCol = 0; checkCol < curShip.getShipSize(); checkCol++) { /// as long as we are checking the column in the row up to the ship's length
					if (curShip.getEndRowSpot() >= size) {
						setShipOOB(true);
						return;
					}
					else {
						/// Iterate over the row in the same column
						isSpotGood(curShip.getEndRowSpot(), getBoardCol());
						curShip.increaseShipRowEnd(); /// up the row end up to the length of the ship
						curShip.increaseShipPieceCounter();
					}
				}
			}
			if (getDigitHere()) { /// once done, check if there is a digit in any spot
				return; /// Get out if so
			}
			else { /// else no digit, good to go
				board[getBoardRow()][getBoardCol()] = std::format(" {} ", curShip.getPieceNum());  /// place the ship
				/// have the starting spot of the ship increase up until the final spot minus 1 to make it the ship size
				if (curShip.getRowNum() < (curShip.getEndRowSpot() - 1)) {
					curShip.nextRow();
				}/// once done, the shipRow doesnt increase so we don't place anymore 
			}
		}
		else { /// we have gone past the boardRow 
			setShipOOB(true);
		}
	}
	else { /// If the board element isn't for the ship, copy whatever is already there
		board[getBoardRow()][getBoardCol() + 1] = board[getBoardRow()][getBoardCol() + 1];
	}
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