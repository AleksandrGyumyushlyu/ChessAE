#include "ChessPiece.h"

ChessPiece::ChessPiece(const std::string& name, const Position& position) : _name(name), _position(position) { }

Position& ChessPiece::position()
{
	return _position;
}

const Position& ChessPiece::position() const
{
	return _position;
}

std::string& ChessPiece::name()
{
	return _name;
}

const std::string& ChessPiece::name() const
{
	return _name;
}