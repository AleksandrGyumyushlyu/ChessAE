#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Pawn : public ChessPiece
{
public:
	Pawn(const std::string& name, const Position& pos);

	bool isValidMove(const Position& pos) const override;

	const bool& wasMoved() const; //getter
	bool& wasMoved(); //setter

private:
	bool _wasMoved;
};