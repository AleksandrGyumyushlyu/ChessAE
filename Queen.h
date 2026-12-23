#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"
#include "Rook.h"
#include "Bishop.h"

class Queen : public Rook, public Bishop
{
public:
	Queen(const std::string& name, const Position& dst);

	bool isValidMove(const Position& dst) const override;
};
