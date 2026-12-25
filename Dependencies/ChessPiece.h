#pragma once
#include <string>
#include "Position.h"

#define BOARD_LEN 8

class ChessPiece {
private:
	std::string _name;
	Position _position;

public:
	ChessPiece(const std::string& name, const Position& position);
	virtual ~ChessPiece() = default;

	const std::string& name() const;
	std::string& name();

	const Position& position() const;
	Position& position();
	
	virtual bool isValidMove(const Position& pos) const = 0;
};
