#pragma once
#include <string>
#include "ChessPiece.h"
#include "Position.h"

class King : public ChessPiece {
private:
	bool _isCheck;

public:
	King(const std::string& name, const Position& pos);

	bool isValidMove(const Position& pos) const override;
	
	const bool& inCheck() const; //getter
	bool& inCheck(); //setter

};