#ifndef CELL_STATUS_GENERATOR_H_
#define CELL_STATUS_GENERATOR_H_

#include <array>

#include "cell.h"
#include "position.h"
#include "status_factory.h"

class GameField;
class RandomSource;

// Gives free passable cells from 0 to Cell::kMaximumStatusCount random statuses.
// The more statuses, the rarer such cells are.
class CellStatusGenerator {
public:
	explicit CellStatusGenerator(RandomSource& randomSource);

	void Generate(GameField& field, int difficulty = 1);

private:
	// Chance (in percent) that a cell gets 0, 1 or 2 statuses; the sum is 100.
	static constexpr std::array<int, Cell::kMaximumStatusCount + 1> kStatusCountPercents = { 70, 25, 5 };

	int DrawStatusCount();
	void AddRandomStatuses(GameField& field, const Position& position, int statusCount);

	RandomSource& random_source_;
	StatusFactory status_factory_;
};

#endif
