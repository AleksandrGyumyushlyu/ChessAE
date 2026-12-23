#include "Queen.h"


Queen::Queen(const std::string& name, const Position& dst)
	: ChessPiece(name, dst), Rook(name, dst), Bishop(name, dst) {}


bool Queen::isValidMove(const Position& dst) const
{
	return Rook::isValidMove(dst) || Bishop::isValidMove(dst);
}