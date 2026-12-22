#include "Position.h"

Position::Position(unsigned int letter, unsigned int number) : _letter(letter), _number(number) { }

unsigned int Position::letter() const
{
	return this->_letter;
}

unsigned int Position::number() const
{
	return this->_number;
}

bool Position::operator==(const Position &other) const
{
	return this->_letter == other.letter() && this->_number == other.number();
}

bool Position::operator!=(const Position &other) const
{
	return !(*this == other);
}
