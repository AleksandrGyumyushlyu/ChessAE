#include "Pawn.h"

Pawn::Pawn(const std::string& name, const Position& pos) : ChessPiece(name, pos), _wasMoved(false) { }

bool Pawn::isValidMove(const Position& pos) const
{
    int dCol = std::abs((int)(pos.letter()) - (int)(this->position().letter()));

    if (this->name() == "P")
    {
        const int dRow = (int)(pos.number()) - (int)(this->position().number());

        if (dCol == 0 && (dRow == 1 || (dRow == 2 && !this->_wasMoved)))
        {
            return true;
        }

        if (dCol == 1 && dRow == 1)
        {
            return true;
        }
        return false;
    }
    else if (this->name() == "p")
    {
        const int dRow = (int)(this->position().number() - (int)(pos.number()));

        if (dCol == 0 && (dRow == 1 || (dRow == 2 && !this->_wasMoved)))
        {
            return true;
        }
        if (dCol == 1 && dRow == 1)
        {
            return true;
        }
        return false;
    }

    return false;
}

const bool& Pawn::wasMoved() const // getter
{
	return _wasMoved;
}

bool& Pawn::wasMoved() // setter
{
	return _wasMoved;
}