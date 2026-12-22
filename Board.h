#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Board
{
public:
	Board();
	const std::string& ToString() const;
	bool IsValidMove(const Position& pos) const;
	std::string Move(Position pos1, Position pos2);
	

private:
	ChessPiece* _board [8][8];
	std::string _turn;
	int _isCheck;

};
