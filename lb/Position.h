#ifndef POSITION_H_
#define POSITION_H_

class Position {
public:
	Position(int row, int column);

	int GetRow() const;
	int GetColumn() const;

	Position Shifted(int rowOffset, int columnOffset) const;

	int DistanceTo(const Position& other) const;

	bool operator==(const Position& other) const;

	bool operator<(const Position& other) const;

private:
	int row_;
	int column_;
};

#endif