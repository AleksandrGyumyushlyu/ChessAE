#include "Rook.h"

Rook::Rook(const std::string& name, const Position& pos) : ChessPiece(name, pos) { }


bool Rook::isValidMove(const Position& dst) const
{
	return (this->position().number() == dst.number()) != (this->position().letter() == dst.letter());
}
