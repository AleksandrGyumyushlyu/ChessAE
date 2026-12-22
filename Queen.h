#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"
#include "Rook.h"
#include "Bishop.h"

class Queen : public Rook, public Bishop
{
public:
	Queen(std::string name, Position pos);

	bool isValidMove(Position pos) const override;
};
