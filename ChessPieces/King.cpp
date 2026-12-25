#include "King.h"
#include "ChessPiece.h"
#include <cmath>

King::King(const std::string& name, const Position& pos) : ChessPiece(name, pos)
{
	_isCheck = false;
}

bool King::isValidMove(const Position &dst) const
{
	if (this->position() == dst)
	{
		return false;
	}

	return std::abs((int)this->position().number() - (int)dst.number()) <= 1 || std::abs((int)this->position().letter() - (int)dst.letter()) <= 1;
}

const bool& King::inCheck() const // getter
{
	return _isCheck;
}

bool& King::inCheck() // setter
{
	return _isCheck;
}

