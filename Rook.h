#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Rook : virtual public ChessPiece
{
public:
	Rook(const std::string& name, const Position& pos);
	virtual ~Rook() = default;

	bool isValidMove(const Position& dst) const override;
};
