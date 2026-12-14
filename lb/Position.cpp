#include "position.h"

#include <cstdlib>

Position::Position(int row, int column)
	: row_(row), column_(column) {
}

int Position::GetRow() const {
	return row_;
}

int Position::GetColumn() const {
	return column_;
}

Position Position::Shifted(int rowOffset, int columnOffset) const {
	return Position(row_ + rowOffset, column_ + columnOffset);
}

int Position::DistanceTo(const Position& other) const {
	return std::abs(row_ - other.row_) + std::abs(column_ - other.column_);
}

bool Position::operator==(const Position& other) const {
	return row_ == other.row_ && column_ == other.column_;
}

bool Position::operator<(const Position& other) const {
	return row_ != other.row_ ? row_ < other.row_ : column_ < other.column_;
}