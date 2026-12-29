#include "Board.h"
#include <iostream>
#include "ChessPiece.h"
#include "Position.h"
#include "Rook.h"
#include "Pawn.h"
#include "King.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include <cctype>

Board::Board() : _whitesTurn(true), _board{}
{
	//white pieces
	this->_board[0][4] = new King("K", Position(0, 4));
	this->_Wking = this->_board[0][4];
	this->_board[0][3] = new Queen("Q", Position(0, 3));
	this->_board[0][0] = new Rook("R", Position(0, 0));
	this->_board[0][7] = new Rook("R", Position(0, 7));
	this->_board[0][1] = new Knight("N", Position(0, 1));
	this->_board[0][6] = new Knight("N", Position(0, 6));
	this->_board[0][2] = new Bishop("B", Position(0, 2));
	this->_board[0][5] = new Bishop("B", Position(0, 5));
	for (int i = 0; i < BOARD_LEN; i++)
	{
		this->_board[1][i] = new Pawn("P", Position(1, i));
	}

	//black pieces
	this->_board[7][4] = new King("k", Position(7, 4));
	this->_Bking = this->_board[7][4];
	this->_board[7][3] = new Queen("q", Position(7, 3));
	this->_board[7][0] = new Rook("r", Position(7, 0));
	this->_board[7][7] = new Rook("r", Position(7, 7));
	this->_board[7][1] = new Knight("n", Position(7, 1));
	this->_board[7][6] = new Knight("n", Position(7, 6));
	this->_board[7][2] = new Bishop("b", Position(7, 2));
	this->_board[7][5] = new Bishop("b", Position(7, 5));
	for (int i = 0; i < BOARD_LEN; i++)
	{
		this->_board[6][i] = new Pawn("p", Position(6, i));
	}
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
			else if (isupper(this->_board[i][j]->name()[0]))
			{	
				board += std::tolower(this->_board[i][j]->name()[0]);
			}
			else
			{
				board += std::toupper(this->_board[i][j]->name()[0]);
			}
		}
	}
	board += (this->_whitesTurn) ? "0" : "1";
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
	if (std::tolower(this->_board[src.number()][src.letter()]->name()[0]) == 'p')
	{
		if (this->_board[dst.number()][dst.letter()] != nullptr)
		{
			if (!this->canPawnCapture(src, dst))
			{
				return "6";
			}
		}
		else
		{
			if (!this->canPawnMove(src, dst))
			{
				return "6";
			}
		}
	}
	if (this->willCheckKing(src, dst, this->_whitesTurn))
	{
		return "4";
	}
	if (this->isMate(src, dst, !this->_whitesTurn))
	{
		return "8";
	}
	if (this->willCheckKing(src, dst, !this->_whitesTurn))
	{
		return "1";
	}

	return "0";
}

bool Board::isPathClear(const Position& src, const Position& dst) const
{
	int num = src.number();
	int letter = src.letter();

	int numStep = (int)dst.number() - (int)src.number();
	int letterStep = (int)dst.letter() - (int)src.letter();

	if (this->_board[src.number()][src.letter()] != nullptr)
	{
		if (std::tolower(this->_board[src.number()][src.letter()]->name()[0]) == 'n')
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

bool Board::canPawnCapture(const Position& src, const Position& dst) const
{
	ChessPiece* srcP = this->_board[src.number()][src.letter()];
	if (srcP->isValidMove(dst))
	{
		if (srcP->name() == "P")
		{
			return Position(srcP->position().number() + 1, srcP->position().letter()) != dst;
		}
		else if (srcP->name() == "p")
		{
			return Position(srcP->position().number() - 1, srcP->position().letter()) != dst;
		}
	}
	return false;
}

bool Board::canPawnMove(const Position& src, const Position& dst) const
{
	ChessPiece* srcP = this->_board[src.number()][src.letter()];
	if (srcP->isValidMove(dst))
	{
		return srcP->position().letter() == dst.letter();
	}
	return false;
}

bool Board::isAttacked(const Position& pos) const
{
	ChessPiece* piece = nullptr;

	for (int i = 0; i < BOARD_LEN; i++)
	{
		for (int j = 0; j < BOARD_LEN; j++)
		{
			if (this->_board[i][j] != nullptr)
			{
				piece = this->_board[i][j];
				if (piece->isValidMove(pos)
					&& this->isPathClear(Position(i, j), pos)
					&& (isupper(this->_board[pos.number()][pos.letter()]->name()[0]) != isupper(piece->name()[0]))
					)
				{
					if (piece->name() == "P" || piece->name() == "p")
					{
						return this->canPawnCapture(piece->position(), pos);
					}
					else
					{
						return true;
					}
				}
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
		inCheck = isAttacked(this->_Wking->position());
	}
	else
	{
		inCheck = isAttacked(this->_Bking->position());
	}
	
	movedPiece->position() = src;
	_board[src.number()][src.letter()] = movedPiece;
	_board[dst.number()][dst.letter()] = captured;

	return inCheck;
}

bool Board::hasAnyLegalMove(bool whiteKingAttacked)
{
	for (int r1 = 0; r1 < BOARD_LEN; ++r1)
	{
		for (int c1 = 0; c1 < BOARD_LEN; ++c1)
		{
			ChessPiece* piece = this->_board[r1][c1];
			if (piece == nullptr)
			{
				continue;
			}
			bool isWhitePiece = std::isupper(static_cast<unsigned char>(piece->name()[0])) != 0;
			if (isWhitePiece != whiteKingAttacked)
			{
				continue;
			}

			Position from(r1, c1);
			for (int r2 = 0; r2 < BOARD_LEN; ++r2)
			{
				for (int c2 = 0; c2 < BOARD_LEN; ++c2)
				{
					if (r1 == r2 && c1 == c2)
					{
						continue;
					}
					Position to(r2, c2);

					ChessPiece* target = this->_board[r2][c2];
					if (target != nullptr)
					{
						bool targetIsWhite = std::isupper((target->name()[0])) != 0;
						if (targetIsWhite == whiteKingAttacked)
						{
							continue;
						}
					}

					if (!piece->isValidMove(to) || !this->isPathClear(from, to))
					{
						continue;
					}

					if (std::tolower((piece->name()[0])) == 'p')
					{
						bool ok = (target != nullptr)
							? this->canPawnCapture(from, to)
							: this->canPawnMove(from, to);
						if (!ok)
						{
							continue;
						}
					}

					if (!willCheckKing(from, to, whiteKingAttacked))
					{
						return true;
					}

					if (!willCheckKing(from, to, whiteKingAttacked))
					{
						return true;
					}
				}
			}
		}
	}
	return false;
}

bool Board::isMate(const Position& src, const Position& dst, bool whiteKingAttacked)
{
	ChessPiece* movedPiece = _board[src.number()][src.letter()];
	if (movedPiece == nullptr)
	{
		return false;
	}
	ChessPiece* captured = _board[dst.number()][dst.letter()];
	Position oldPos = movedPiece->position();

	_board[dst.number()][dst.letter()] = movedPiece;
	_board[src.number()][src.letter()] = nullptr;
	movedPiece->position() = dst;

	bool kingInCheck = whiteKingAttacked
		? isAttacked(_Wking->position())
		: isAttacked(_Bking->position());

	bool mate = false;
	if (kingInCheck)
	{
		mate = !hasAnyLegalMove(whiteKingAttacked);
	}

	movedPiece->position() = oldPos;
	_board[src.number()][src.letter()] = movedPiece;
	_board[dst.number()][dst.letter()] = captured;

	return mate;
}

std::string Board::move(const Position& src, const Position& dst)
{
	std::string code = isValidMove(src, dst);

	if (code == "0" || code == "1" || code == "8")
	{
		delete this->_board[dst.number()][dst.letter()];
		this->_board[dst.number()][dst.letter()] = this->_board[src.number()][src.letter()];
		this->_board[src.number()][src.letter()] = nullptr;
		this->_board[dst.number()][dst.letter()]->position() = dst;
		this->_whitesTurn = !this->_whitesTurn;

		if (this->_board[dst.number()][dst.letter()]->name() == "p" || this->_board[dst.number()][dst.letter()]->name() == "P")
		{
			((Pawn*)(this->_board[dst.number()][dst.letter()]))->wasMoved() = true;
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
		}
		else
		{
			if (this->_whitesTurn)
			{
				((King*)(this->_Bking))->inCheck() = false;
			}
			else
			{
				((King*)(this->_Wking))->inCheck() = false;
			}
		}
	}

	return code;
}

std::string Board::graphicMove(const std::string& move)
{
	unsigned int letter1 = move[0];
	unsigned int number1 = move[1];
	unsigned int letter2 = move[2];
	unsigned int number2 = move[3];

	std::cout << letter1 << " " << number1 << " " << letter2 << " " << number2 << " " << std::endl;
	letter1 -= 'a';		
	letter2 -= 'a';
	--number1 -= '0';
	--number2 -= '0';
	
	std::cout << letter1 << " " << number1 << " " << letter2 << " " << number2 << " " << std::endl;

	return this->move(Position(number1, letter1), Position(number2, letter2));
}