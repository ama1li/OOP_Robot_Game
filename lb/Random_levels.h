#ifndef RANDOM_LEVELS_H_
#define RANDOM_LEVELS_H_

#include "game_level.h"
#include <memory>

template<int LevelCount>
class RandomLevels {
public:
	static_assert(LevelCount >= 0, "Invalid level count");
	int GetLevelCount() const {
		return LevelCount;
	}
	bool HasLevel(int index) const {
		return index >= 0 && (LevelCount == 0 || index < LevelCount);
	}
	std::unique_ptr<GameLevel> Create(int index, unsigned int seed, Robot* player) const {
		return std::make_unique<GameLevel>(RandomSource(seed), index + 1, std::nullopt, player);
	}
};

#endif
