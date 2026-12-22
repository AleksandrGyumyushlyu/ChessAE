#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Knight : public ChessPiece
{
public:
	Knight(const std::string& name, const Position& pos);

	bool isValidMove(const Position& pos) const override;
};
