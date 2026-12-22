#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Bishop : virtual public ChessPiece {
public:
	Bishop(const std::string& name, const Position& pos);

	bool isValidMove(const Position& pos) const override;
};
