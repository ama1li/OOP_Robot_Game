#ifndef ROBOT_MOVER_H_
#define ROBOT_MOVER_H_

#include <map>
#include <optional>

#include "game_field.h"
#include "position.h"

class Robot;

class RobotMover {
public:
	static constexpr int kInteractionEnergyCost = 10;

	enum class Direction {
		kUp,
		kDown,
		kLeft,
		kRight
	};

	enum class MoveResult {
		kMoved,
		kBlocked,
		kInteracted,
		kNotEnoughEnergy,
		kMovementBlocked,
		kInvalidAction  
	};

	explicit RobotMover(GameField& field);
	std::optional<Position> GetTargetPosition(const Position& currentPosition,
		Direction direction) const;

	MoveResult MoveRobot(Robot& robot, Direction direction);

	MoveResult MoveRobot(Robot& robot, Direction direction, int maximumCellCount);

private:
	static const std::map<Direction, Position> kDirectionOffsets;

	MoveResult InteractWithOccupant(Robot& robot, Robot& occupant);

	GameField& field_;
};

#endif