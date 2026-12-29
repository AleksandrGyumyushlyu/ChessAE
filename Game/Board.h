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
	~Board();

	bool isPathClear(const Position& src, const Position& dst) const;
	bool canPawnCapture(const Position& src, const Position& dst) const;
	bool canPawnMove(const Position& src, const Position& dst) const;
	bool isAttacked(const Position& pos) const;
	bool willCheckKing(const Position& src, const Position& dst, bool whiteKingAttacked);
	bool isMate(const Position& src, const Position& dst, bool whiteKingAttacked);
	bool hasAnyLegalMove(bool whiteKingAttacked);

	std::string isValidMove(const Position& src, const Position& dst);
	std::string graphicMove(const std::string& move);
	std::string move(const Position& src, const Position& dst);

	std::string ToString() const;
};