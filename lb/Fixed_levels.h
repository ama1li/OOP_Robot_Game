#ifndef FIXED_LEVELS_H_
#define FIXED_LEVELS_H_

#include "game_level.h"
#include <memory>
#include <vector>

class FixedLevels {
public:
	explicit FixedLevels(const std::vector<std::string>& layouts) : layouts_(layouts) {
	}
	int GetLevelCount() const {
		return static_cast<int>(layouts_.size());
	}
	bool HasLevel(int index) const {
		return index >= 0 && static_cast<std::size_t>(index) < layouts_.size();
	}
	std::unique_ptr<GameLevel> Create(int index, unsigned int seed, Robot* player) const {
		return std::make_unique<GameLevel>(RandomSource(seed), 1, layouts_.at(index), player);
	}
private:
	std::vector<std::string> layouts_;
};

#endif

