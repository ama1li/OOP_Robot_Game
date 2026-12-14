#ifndef LEVEL_RUNNER_H_
#define LEVEL_RUNNER_H_

#include <functional>
#include <utility>

#include "game_session.h"
#include "game_level.h"
#include "console_input_reader.h"
#include "visual_style.h"

class LevelRunner {
public:
	LevelRunner(ConsoleInputReader& input, std::ostream& output, std::function<void()> frame = {}) : input_(input),
		output_(output), frame_(std::move(frame)) {
	}
	GameSession::State Run(GameLevel& level, const VisualStyle& style, int number, int count);
	template<typename Visualization>
	VisualStyle CreateStyle() {
		return Visualization().Create(output_);
	}
private:
	ConsoleInputReader& input_;
	std::ostream& output_;
	std::function<void()> frame_;
};

#endif
