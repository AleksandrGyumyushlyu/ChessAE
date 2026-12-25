#pragma once
#include "ChessPiece.h"

class King : public ChessPiece {
private:
	bool _isCheck;

public:
	King(const std::string& name, const Position& dst);

	bool isValidMove(const Position& pos) const override;
	
	const bool& inCheck() const; //getter
	bool& inCheck(); //setter

};
