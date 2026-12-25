#pragma once

class Position {
private:
	unsigned int _letter; // Number that represents letter on a chess board
	unsigned int _number;

public:
	Position(unsigned int number, unsigned int letter);
	~Position() = default;
	
	unsigned int letter() const;
	unsigned int number() const;

	bool operator==(const Position& other) const;
	bool operator!=(const Position& other) const;
};
