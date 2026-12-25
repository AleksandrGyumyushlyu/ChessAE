#include "Board.h"
#include <iostream>
#include "ChessPiece.h"
#include "Position.h"
#include "Rook.h"
#include "King.h"
#include <cctype>

Board::Board()
{
	//white pieces
	this->_board[0][3] = new King("K", Position(0, 3));
	this->_Wking = this->_board[0][3];
	this->_board[0][0] = new Rook("R", Position(0, 0));
	this->_board[0][7] = new Rook("R", Position(0, 7));

	//black pieces
	this->_board[7][3] = new King("k", Position(7, 3));
	this->_Bking = this->_board[7][3];
	this->_board[7][0] = new Rook("r", Position(7, 0));
	this->_board[7][7] = new Rook("r", Position(7, 7));

	this->_whitesTurn = true;
}

Board::~Board()
{
	for (int i = 0; i < BOARD_LEN; i++)
	{
		for (int j = 0; j < BOARD_LEN; j++)
		{
			if (this->_board[i][j] != nullptr)
			{
				delete this->_board[i][j];
			}
		}
	}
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

std::string Board::isValidMove(const Position& src, const Position& dst)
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
	if (this->willCheckKing(src, dst, this->_whitesTurn))
	{
		return "4";
	}
	if (this->willCheckKing(src, dst, !this->_whitesTurn))
	{
		return "1";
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

bool Board::isAttacked(const Position& pos, bool whiteTurn) const
{
	for (int i = 0; i < BOARD_LEN; i++)
	{
		for (int j = 0; j < BOARD_LEN; j++)
		{
			if (this->_board[i][j] != nullptr && this->_board[i][j]->isValidMove(pos)
				&& this->isPathClear(Position(i, j) , pos)
				&& whiteTurn == !isupper(this->_board[i][j]->name()[0]))
			{
				return true;
			}
		}
	}

	return false;
}

bool Board::willCheckKing(const Position& src, const Position& dst, bool whiteKingAttacked)
{
	ChessPiece* movedPiece = this->_board[src.number()][src.letter()];
	ChessPiece* captured = this->_board[dst.number()][dst.letter()];

	bool inCheck = false;

	_board[dst.number()][dst.letter()] = movedPiece;
	_board[src.number()][src.letter()] = nullptr;
	movedPiece->position() = dst;

	if (whiteKingAttacked)
	{
		inCheck = isAttacked(this->_Wking->position(), this->_whitesTurn);
	}
	else
	{
		inCheck = isAttacked(this->_Bking->position(), this->_whitesTurn);
	}
	
	movedPiece->position() = src;
	_board[src.number()][src.letter()] = movedPiece;
	_board[dst.number()][dst.letter()] = captured;

	return inCheck;
}

std::string Board::move(const Position& src, const Position& dst)
{
	std::string code = isValidMove(src, dst);

	if (code == "0")
	{
		delete this->_board[dst.number()][dst.letter()];
		this->_board[dst.number()][dst.letter()] = this->_board[src.number()][src.letter()];
		this->_board[src.number()][src.letter()] = nullptr;
		this->_board[dst.number()][dst.letter()]->position() = dst;

		this->_whitesTurn = !this->_whitesTurn;
	}

	if (code == "1")
	{
		if (this->_whitesTurn)
		{
			((King*)(this->_Bking))->inCheck() = true;
		}
		else
		{
			((King*)(this->_Wking))->inCheck() = true;
		}
		this->_whitesTurn = !this->_whitesTurn;
	}

	return code;
}
