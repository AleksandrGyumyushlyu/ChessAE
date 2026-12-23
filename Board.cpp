#include "Board.h"
#include <iostream>
#include "Rook.h"
#include <cctype>


#define ROWS 8
#define COLS 8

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

	for (int i = 0; i < ROWS; i++)
	{
		for (int j = 0; j < COLS; j++)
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
	if (!isalpha(this->_board[src.number()][src.letter()]->name()[0]))
	{
		return "2";
	}
	if (src.number() >= ROWS || src.letter() >= COLS || dst.number() >= ROWS || dst.letter() >= COLS)
	{
		return "5";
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
	
	
	return "0";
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
