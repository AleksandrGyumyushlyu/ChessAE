#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Rook : virtual public ChessPiece
{
public:
	Rook(std::string name, Position pos);

	bool isValidMove(Position pos) const override;
};

