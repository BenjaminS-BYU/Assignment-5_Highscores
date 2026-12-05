#include "Ship.h" // Includes String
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
void Ship::setIsSunk(bool sunkOrNah) {
	isSunk = sunkOrNah;
	return;
}
 bool Ship::getIsSunk() const{
	return isSunk;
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


void Ship::increaseHits() {
	amountOfHits++;
	return;
}
void Ship::nextRow() {
	rowNum++;
	return;
}

void Ship::increaseShipPieceCounter() {
	shipPieceCounter++;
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

void Ship::setRandomPlacement() {
	setRowNum(randNum(10));
	setColNum(randNum(10));
	setAlignNum(randNum(2));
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