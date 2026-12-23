#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class Board {
private:
	ChessPiece* _board[8][8]; // Board array

	ChessPiece* _Bking; // Black king pointer
	ChessPiece* _Wking; // White king pointer

	bool _whitesTurn; // is white turn
public:
	Board();

	std::string isValidMove(const Position& src, const Position& dst) const;
	bool isPathClear(const Position& src, const Position& dst) const;
	std::string move(const Position& src, const Position& dst);

	std::string ToString() const;
	
};
