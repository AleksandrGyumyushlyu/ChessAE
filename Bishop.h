#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Bishop : virtual public ChessPiece
{
public:
	Bishop(std::string name, Position pos);

	bool isValidMove(Position pos) const override;
};
