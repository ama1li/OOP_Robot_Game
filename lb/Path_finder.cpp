#include "path_finder.h"

#include <algorithm>
#include <functional>
#include <queue>

PathFinder::PathFinder(const GameField& field, const RobotMover& mover)
	: field_(field), mover_(mover) {
}

std::optional<std::vector<RobotMover::Direction>> PathFinder::FindPath(const Position& start,
	const Position& goal) const {
	using QueueEntry = std::pair<int, Position>;
	std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>>
		positionsToVisit;
	std::map<Position, int> lowestCostToPosition;
	PreviousStepMap previousSteps;

	lowestCostToPosition.emplace(start, 0);
	positionsToVisit.emplace(0, start);
	while (!positionsToVisit.empty()) {
		const QueueEntry entry = positionsToVisit.top();
		positionsToVisit.pop();
		const int currentCost = entry.first;
		const Position currentPosition = entry.second;
		if (currentPosition == goal) {
			return RestorePath(previousSteps, start, goal);
		}
		const auto lowestKnownCost = lowestCostToPosition.find(currentPosition);
		if (lowestKnownCost != lowestCostToPosition.end() && currentCost > lowestKnownCost->second) {
			continue;
		}
		for (const RobotMover::Direction direction : kAllDirections) {
			const std::optional<Position> nextPosition =
				mover_.GetTargetPosition(currentPosition, direction);
			if (!nextPosition.has_value() || !CanEnter(*nextPosition, goal)) {
				continue;
			}
			const int nextCost = currentCost + field_.GetMovementCost(*nextPosition);
			const auto knownCost = lowestCostToPosition.find(*nextPosition);
			if (knownCost != lowestCostToPosition.end() && knownCost->second <= nextCost) {
				continue;
			}
			lowestCostToPosition.insert_or_assign(*nextPosition, nextCost);
			previousSteps.insert_or_assign(*nextPosition,
				std::make_pair(currentPosition, direction));
			positionsToVisit.emplace(nextCost, *nextPosition);
		}
	}
	return std::nullopt;
}

bool PathFinder::CanEnter(const Position& position, const Position& goal) const {
	return (position == goal) ? field_.IsPassable(position) : field_.IsFree(position);
}

std::optional<std::vector<RobotMover::Direction>> PathFinder::RestorePath(
	const PreviousStepMap& previousSteps, const Position& start, const Position& goal) const {
	std::vector<RobotMover::Direction> reversedPath;
	Position position = goal;
	while (!(position == start)) {
		const auto previousStep = previousSteps.find(position);
		if (previousStep == previousSteps.end()) {
			return std::nullopt;
		}
		reversedPath.push_back(previousStep->second.second);
		position = previousStep->second.first;
	}
	std::reverse(reversedPath.begin(), reversedPath.end());
	return reversedPath;
}