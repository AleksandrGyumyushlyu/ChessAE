#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Board
{
public:
	Board();
	const std::string& ToString() const;
	bool isValidMove(const Position& pos) const;
	std::string move(Position pos1, Position pos2);
	

private:
	ChessPiece* _board [8][8];
	std::string _turn;
	ChessPiece* _Bking;
	ChessPiece* _Wking;
	
};
