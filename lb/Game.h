#ifndef GAME_H_
#define GAME_H_

#include "level_runner.h"
#include <memory>
#include <utility>
#include "standard_visualization.h"

template<typename LevelStrategy, typename Visualization = StandardVisualization>
class Game {
public:
	Game(LevelStrategy strategy, LevelRunner& runner, unsigned int seed)
		: strategy_(std::move(strategy)), runner_(runner), seed_(seed) {
	}
	GameSession::State Run() {
		const VisualStyle style = runner_.CreateStyle<Visualization>();
		std::unique_ptr<GameLevel> level;
		for (int index = 0; strategy_.HasLevel(index); ++index) {
			auto next = strategy_.Create(index, seed_ + static_cast<unsigned int>(index), level
				? &level->GetPlayerRobot() : nullptr);
			level = std::move(next);
			const auto state = runner_.Run(*level, style, index + 1, strategy_.GetLevelCount());
			if (state != GameSession::State::kVictory) {
				return state;
			}
		}
		return GameSession::State::kVictory;
	}
private:
	LevelStrategy strategy_;
	LevelRunner& runner_;
	unsigned int seed_;
};

#endif
