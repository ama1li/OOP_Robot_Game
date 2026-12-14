#include "level_validator.h"

#include <array>
#include <queue>

#include "game_level.h"

bool LevelValidator::IsValid(const std::string& layout) const {
	if (layout.size() != GameLevel::kLayoutSize ||
		layout.find_first_not_of(GameLevel::kLayoutSymbols) != std::string::npos) {
		return false;
	}
	const auto indexOf = [](const Position& position) {
		return position.GetRow() * GameLevel::kColumns + position.GetColumn();
		};
	std::string terrain = layout;
	for (int row = 0; row < RobotFactory::kSideLength; ++row) {
		for (int column = 0; column < RobotFactory::kSideLength; ++column) {
			const int index = indexOf(GameLevel::kFactorySpawn.Shifted(row, column));
			if (terrain[index] == '#') {
				return false;
			}
			terrain[index] = '#';
		}
	}
	std::array<bool, GameLevel::kLayoutSize> visited{};
	const int start = indexOf(GameLevel::kPlayerSpawn);
	if (terrain[start] == '#') {
		return false;
	}
	std::queue<int> pending;
	pending.push(start);
	visited[start] = true;
	while (!pending.empty()) {
		const int current = pending.front();
		pending.pop();
		for (int next : {current - GameLevel::kColumns, current + GameLevel::kColumns,
			current - 1, current + 1}) {
			if (next < 0 || next >= GameLevel::kLayoutSize || visited[next] || terrain[next] == '#') {
				continue;
			}
			if ((next == current - 1 || next == current + 1) &&
				next / GameLevel::kColumns != current / GameLevel::kColumns) {
				continue;
			}
			visited[next] = true;
			pending.push(next);
		}
	}
	if (!visited[indexOf(GameLevel::kAllySpawn)]) {
		return false;
	}
	for (const Position& position : GameLevel::kEnemySpawns) {
		if (!visited[indexOf(position)]) {
			return false;
		}
	}
	return true;
}
