#include "Board.h"
#include <iostream>
#include "ChessPiece.h"
#include "Rook.h"
#include <cctype>

Board::Board()
{
	//white pieces
	this->_board[0][0] = new Rook("R", Position(0,0));
	this->_board[0][7] = new Rook("R", Position(0,7));

	//black pieces
	this->_board[7][0] = new Rook("r", Position(7, 0));
	this->_board[7][7] = new Rook("r", Position(7, 7));

	this->_whitesTurn = true;
}

std::string Board::ToString() const
{
	std::string board = "";

	for (int i = 0; i < BOARD_LEN; i++)
	{
		for (int j = 0; j < BOARD_LEN; j++)
		{
			if (this->_board[i][j] == nullptr)
			{
				board += "#";
			}
			else
			{
				board = board + this->_board[i][j]->name();
			}
		}
	}
	return board;
}

std::string Board::isValidMove(const Position& src, const Position& dst) const
{
	if (src.number() >= BOARD_LEN || src.letter() >= BOARD_LEN || dst.number() >= BOARD_LEN || dst.letter() >= BOARD_LEN)
	{
		return "5";
	}
	if (this->_board[src.number()][src.letter()] == nullptr)
	{
		return "2";
	}
	if (src == dst)
	{
		return "7";
	}
	if (this->_whitesTurn && !isupper(this->_board[src.number()][src.letter()]->name()[0]))
	{
		return "2";
	}
	if (!this->_whitesTurn && isupper(this->_board[src.number()][src.letter()]->name()[0]))
	{
		return "2";
	}
	if (this->_whitesTurn && (this->_board[dst.number()][dst.letter()] != nullptr && isupper(this->_board[dst.number()][dst.letter()]->name()[0])))
	{
		return "3";
	}
	if (!this->_whitesTurn && (this->_board[dst.number()][dst.letter()] != nullptr && !isupper(this->_board[dst.number()][dst.letter()]->name()[0])))
	{
		return "3";
	}
	if (!this->_board[src.number()][src.letter()]->isValidMove(dst))
	{
		return "6";
	}
	if (!this->isPathClear(src, dst))
	{
		return "6";
	}

	return "0";
}

bool Board::isPathClear(const Position& src, const Position& dst) const
{
	unsigned int num = src.number();
	unsigned int letter = src.letter();

	int numStep = (int)dst.number() - (int)src.number();
	int letterStep = (int)dst.letter() - (int)src.letter();

	if (_board[src.number()][src.letter()] != nullptr)
	{
		if (_board[src.number()][src.letter()]->name() == "N" || _board[src.number()][src.letter()]->name() == "n")
		{
			return true;
		}
	}

	if (numStep < 0)
	{
		numStep = -1;
	}
	else if (numStep > 0)
	{
		numStep = 1;
	}
	else
	{
		numStep = 0;
	}

	if (letterStep < 0)

	{
		letterStep = -1;
	}
	else if (letterStep > 0)
	{
		letterStep = 1;
	}
	else
	{
		letterStep = 0;
	}

	num += numStep;
	letter += letterStep;

	while (num != dst.number() || letter != dst.letter())
	{
		if (_board[num][letter] != nullptr)
		{
			return false;
		}

		num += numStep;
		letter += letterStep;
	}

	return true;
}

std::string Board::move(const Position& src, const Position& dst)
{
	if (this->isValidMove(src, dst) != "0")
	{
		return isValidMove(src, dst);
	}
	this->_board[dst.number()][dst.letter()] = this->_board[src.number()][src.letter()];
	this->_board[src.number()][src.letter()] = nullptr;
	return "0";
}
