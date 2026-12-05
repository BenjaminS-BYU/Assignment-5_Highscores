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


void Ship::increaseHits() {
	amountOfHits++;
	return;
}
void Ship::nextRow() {
	rowNum++;
	return;
}