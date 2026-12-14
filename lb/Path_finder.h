#ifndef PATH_FINDER_H_
#define PATH_FINDER_H_

#include <array>
#include <map>
#include <optional>
#include <utility>
#include <vector>

#include "game_field.h"
#include "position.h"
#include "robot_mover.h"

class PathFinder {
public:
	PathFinder(const GameField& field, const RobotMover& mover);

	std::optional<std::vector<RobotMover::Direction>> FindPath(const Position& start,
		const Position& goal) const;

private:
	using PreviousStepMap = std::map<Position, std::pair<Position, RobotMover::Direction>>;

	static constexpr std::array<RobotMover::Direction, 4> kAllDirections = {
		RobotMover::Direction::kUp,
		RobotMover::Direction::kDown,
		RobotMover::Direction::kLeft,
		RobotMover::Direction::kRight
	};

	bool CanEnter(const Position& position, const Position& goal) const;
	std::optional<std::vector<RobotMover::Direction>> RestorePath(
		const PreviousStepMap& previousSteps, const Position& start, const Position& goal) const;

	const GameField& field_;
	const RobotMover& mover_;
};

#endif