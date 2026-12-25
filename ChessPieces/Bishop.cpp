#include "Bishop.h"


Bishop::Bishop(const std::string& name, const Position& dst) 
	: ChessPiece(name, dst) {}


bool Bishop::isValidMove(const Position& dst) const 
{
	int dx = this->position().letter() - dst.letter();
	dx = abs(dx);
	int dy = this->position().number() - dst.number();
	dy = abs(dy);

	if (dx == dy && dx != 0)
	{
		return true;
	}	
	return false;
}