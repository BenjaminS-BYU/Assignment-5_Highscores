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


