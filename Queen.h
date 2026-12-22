#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"
#include "Rook.h"
#include "Bishop.h"

class Queen : public Rook, public Bishop
{
public:
	Queen(const std::string& name, const Position& pos);

	bool isValidMove(const Position& pos) const override;
};
