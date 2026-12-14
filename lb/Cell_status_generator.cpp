#include "cell_status_generator.h"
#include <algorithm>

#include "game_field.h"
#include "random_source.h"

CellStatusGenerator::CellStatusGenerator(RandomSource& randomSource)
	: random_source_(randomSource) {
}

void CellStatusGenerator::Generate(GameField& field, int difficulty) {
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			const Position position(row, column);
			if (field.IsFree(position)) {
				AddRandomStatuses(field, position, std::min(2, DrawStatusCount() + (random_source_.NextInt(1,
					100) <= (std::min(12, std::max(0, difficulty - 1)) * 5) ? 1 : 0)));
			}
		}
	}
}

int CellStatusGenerator::DrawStatusCount() {
	int roll = random_source_.NextInt(1, 100);
	for (std::size_t statusCount = 0; statusCount < kStatusCountPercents.size(); ++statusCount) {
		if (roll <= kStatusCountPercents[statusCount]) {
			return static_cast<int>(statusCount);
		}
		roll -= kStatusCountPercents[statusCount];
	}
	return 0;
}

void CellStatusGenerator::AddRandomStatuses(GameField& field, const Position& position,
	int statusCount) {
	std::vector<StatusFactory::Kind> availableKinds = status_factory_.GetAllKinds();
	for (int index = 0; index < statusCount && !availableKinds.empty(); ++index) {
		const int kindIndex = random_source_.NextInt(0, static_cast<int>(availableKinds.size()) - 1);
		field.AddCellStatus(position, availableKinds[kindIndex]);
		availableKinds.erase(availableKinds.begin() + kindIndex);
	}
}
