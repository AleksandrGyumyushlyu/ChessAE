#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class King : public ChessPiece
{
public:
	King(std::string name, Position pos);

	bool isValidMove(Position pos) const override;
	
	const bool& inCheck() const; //getter
	bool& inCheck(); //setter


private:
	bool _isCheck;
};