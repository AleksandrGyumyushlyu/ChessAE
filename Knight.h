#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Knight : public ChessPiece
{
public:
	Knight(std::string name, Position pos);

	bool isValidMove(Position pos) const override;
};
