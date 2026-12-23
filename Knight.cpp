#include "Knight.h"


Knight::Knight(const std::string& name, const Position& dst)
	: ChessPiece(name, dst) {}


bool Knight::isValidMove(const Position& dst) const
{
	int dx = this->position().letter() - dst.letter();
	dx = abs(dx);
	int dy = this->position().number() - dst.number();
	dy = abs(dy);

	if ((dy == 2 && dx == 1) || (dy == 1 && dx == 2))
	{
		return true;
	}
	return false;
}