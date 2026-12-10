#include "Ship.h" // Includes String
#include "functions.h"
#include <random>
/// Ship functions

std::string Ship::getName() const{
	return name;
}
int Ship::getShipSize() const {
	return shipSize;
}
void Ship::setRowNum(int row) {
	rowNum = row;
	return;
}
 int Ship::getRowNum() const{
	return rowNum;
}
void Ship::setColNum(int col) {
	colNum = col;
	return;
}
 int Ship::getColNum() const{
	return colNum;
}
 int Ship::getAmountOfHits() const{
	return amountOfHits;
}
 int Ship::getPieceNum() const{
	return pieceNum;
}

 int Ship::getAlignNum() const {
	 return alignNum;
 }
 int Ship::getShipPieceCounter() const {
	 return shipPieceCounter;
 }
 int Ship::getEndRowSpot() const {
	 return endRowSpot;
 }

 bool Ship::getRowIsChecked() const {
	 return rowIsChecked;
 }

 bool Ship::getColIsChecked() const {
	 return colIsChecked;
 }

 bool Ship::getIsFloating() const {
	 return isFloating;
 }

 int Ship::getHitToSink() const {
	 return hitToSink;
 }

 bool Ship::getIsHitShip() const {
	 return isHit;
 }


void Ship::increaseHits() {
	amountOfHits++;
	return;
}
void Ship::nextRow() {
	rowNum++;
	return;
}

void Ship::nextCol() {
	colNum++;
	return;
}

void Ship::increaseShipPieceCounter() {
	shipPieceCounter++;
	return;
}

void Ship::increaseHitToSinkCounter() {
	hitToSink++;
	return;
}

void Ship::increaseShipRowEnd() {
	endRowSpot++;
	return;
}

void Ship::setAlignNum(int aN) {
	alignNum = aN;
	return;
}
void Ship::setEndRowSpot(int endSpot) {
	endRowSpot = endSpot;
	return;
}

void Ship::setRowIsChecked(bool set) {
	rowIsChecked = set;
	return;
}

void Ship::setColIsChecked(bool set) {
	colIsChecked = set;
	return;
}

void Ship::setShipPieceCounter(int set) {
	shipPieceCounter = set;
	return;
}

void Ship::setIsFloating(bool set) {
	isFloating = set;
	return;
}

void Ship::setIsHitShip(bool set) {
	isHit = set;
	return;
}

void Ship::setRandomPlacement() {
	setRowIsChecked(false);
	setColIsChecked(false);
	setShipPieceCounter(0);
	setAlignNum(randNum(2));
	// if the ship size Plus the row or col is greater than 11, repick
	if (getAlignNum() == 1) { 
		// For horizontal, if the column is too close to the end of the board, 
		// or the col Plus the ship size is greater than 11, then we can pick the number again
		setRowNum(randNum(10));
		do {
			setColNum(randNum(10));
		} while ((getShipSize() + getColNum()) > 11);
	}
	else {
		setColNum(randNum(10));
		do {
			setRowNum(randNum(10));
		} while ((getShipSize() + getRowNum()) > 11);
	}
	return;
}
int Ship::randNum(int amount) {
	// Just googled this, also we did this in class i believe
	// 1. Obtain a seed from the hardware
	std::random_device rd;

	// 2. Seed the Mersenne Twister engine
	std::mt19937 gen(rd());

	// 3. Define the range (inclusive)
	std::uniform_int_distribution<int> dist(1, amount);
	return dist(gen); // should return a number from 1 to the provided amount
}