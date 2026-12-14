#include "robot_mover.h"

#include "robot.h"

const std::map<RobotMover::Direction, Position> RobotMover::kDirectionOffsets = {
	{ Direction::kUp, Position(-1, 0) },
	{ Direction::kDown, Position(1, 0) },
	{ Direction::kLeft, Position(0, -1) },
	{ Direction::kRight, Position(0, 1) }
};

RobotMover::RobotMover(GameField& field)
	: field_(field) {
}

std::optional<Position> RobotMover::GetTargetPosition(const Position& currentPosition,
	Direction direction) const {
	const auto offsetIterator = kDirectionOffsets.find(direction);
	if (offsetIterator == kDirectionOffsets.end()) {
		return std::nullopt;
	}
	return currentPosition.Shifted(offsetIterator->second.GetRow(), offsetIterator->second.GetColumn());
}

RobotMover::MoveResult RobotMover::MoveRobot(Robot& robot, Direction direction) {
	return MoveRobot(robot, direction, robot.GetSpeed());
}

RobotMover::MoveResult RobotMover::MoveRobot(Robot& robot, Direction direction,
	int maximumCellCount) {
	if (!robot.IsAlive() || maximumCellCount <= 0) {
		return MoveResult::kInvalidAction;
	}
	int remainingDistance = robot.GetSpeed();  
	int movedCellCount = 0;
	while (remainingDistance > 0 && movedCellCount < maximumCellCount) {
		const std::optional<Position> currentPosition = field_.FindRobotPosition(robot);
		if (!currentPosition.has_value()) {
			return MoveResult::kInvalidAction;
		}
		const std::optional<Position> targetPosition =
			GetTargetPosition(*currentPosition, direction);
		if (!targetPosition.has_value()) {
			return MoveResult::kInvalidAction;
		}
		if (!field_.IsPassable(*targetPosition)) {
			break;
		}
		Robot* occupant = field_.GetRobotAt(*targetPosition);
		if (occupant != nullptr) {
			if (movedCellCount > 0 && robot.GetEnergy() < kInteractionEnergyCost) {
				break;
			}
			return InteractWithOccupant(robot, *occupant);
		}
		if (robot.GetStatuses().BlocksMovement()) {
			return (movedCellCount > 0) ? MoveResult::kMoved : MoveResult::kMovementBlocked;
		}
		const int movementCost = field_.GetMovementCost(*targetPosition);
		if (movedCellCount > 0 && movementCost > remainingDistance) {
			break;
		}
		if (!field_.MoveRobot(robot, *targetPosition)) {
			break;
		}
		++movedCellCount;
		remainingDistance -= movementCost;
	}
	return (movedCellCount > 0) ? MoveResult::kMoved : MoveResult::kBlocked;
}

RobotMover::MoveResult RobotMover::InteractWithOccupant(Robot& robot, Robot& occupant) {
	if (robot.GetEnergy() < kInteractionEnergyCost) {
		return MoveResult::kNotEnoughEnergy;
	}
	robot.SpendEnergy(kInteractionEnergyCost);
	robot.InteractWith(occupant);
	field_.RemoveDeadRobots();
	return MoveResult::kInteracted;
}