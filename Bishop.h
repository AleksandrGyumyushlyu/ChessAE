#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Bishop : virtual public ChessPiece {
public:
	Bishop(const std::string& name, const Position& dst);

	bool isValidMove(const Position& dst) const override;
};
