#include "Bishop.h"


Bishop::Bishop(const std::string& name, const Position& dst) 
	: ChessPiece(name, dst) {}


bool Bishop::isValidMove(const Position& dst) const 
{
	if ((this->position().number() + 1) - (this->position().number() + 1) == (dst.number() + 1) - (dst.letter() + 1))
	{
		return true;
	}
	if ((this->position().number() + 1 == dst.number()) && (this->position().letter() - 1 == dst.letter()))
	{
		return true;
	}
	if ((this->position().number() - 1 == dst.number()) && (this->position().letter() + 1 == dst.letter()))
	{
		return true;
	}
	return false;
}