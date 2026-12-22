#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Rook : virtual public ChessPiece
{
public:
	Rook(const std::string& name, const Position& pos);

	bool isValidMove(const Position& pos) const override;
};

