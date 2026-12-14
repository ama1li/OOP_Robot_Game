#include "game_field.h"

#include <algorithm>
#include <utility>

#include "random_source.h"
#include "robot.h"
#include "robot_factory.h"

GameField::GameField(int rowCount, int columnCount, RandomSource& randomSource)
	: row_count_(std::clamp(rowCount, kMinimumSideLength, kMaximumSideLength)),
	column_count_(std::clamp(columnCount, kMinimumSideLength, kMaximumSideLength)),
	random_source_(randomSource) {
	cells_.assign(static_cast<std::size_t>(row_count_) * column_count_, Cell());
}

int GameField::GetRowCount() const {
	return row_count_;
}

int GameField::GetColumnCount() const {
	return column_count_;
}

bool GameField::IsInside(const Position& position) const {
	return position.GetRow() >= 0 && position.GetRow() < row_count_
		&& position.GetColumn() >= 0 && position.GetColumn() < column_count_;
}

bool GameField::IsPassable(const Position& position) const {
	const Cell* cell = FindCell(position);
	return cell != nullptr && cell->IsPassable();
}

bool GameField::IsFree(const Position& position) const {
	return IsPassable(position) && GetRobotAt(position) == nullptr;
}

bool GameField::SetPassable(const Position& position, bool isPassable) {
	Cell* cell = FindCell(position);
	if (cell == nullptr) {
		return false;
	}
	if (!isPassable && GetRobotAt(position) != nullptr) {
		return false;
	}
	if (isPassable && IsFactoryAt(position)) {
		return false;
	}
	cell->SetPassable(isPassable);
	return true;
}

int GameField::GetMovementCost(const Position& position) const {
	const Cell* cell = FindCell(position);
	return (cell != nullptr) ? cell->GetMovementCost() : kOutsideMovementCost;
}

bool GameField::SetMovementCost(const Position& position, int movementCost) {
	Cell* cell = FindCell(position);
	return cell != nullptr && cell->SetMovementCost(movementCost);
}

std::vector<Position> GameField::FindPositionsInRadius(const Position& center, int radius) const {
	std::vector<Position> positions;
	const int firstRow = std::max(0, center.GetRow() - radius);
	const int lastRow = std::min(row_count_ - 1, center.GetRow() + radius);
	const int firstColumn = std::max(0, center.GetColumn() - radius);
	const int lastColumn = std::min(column_count_ - 1, center.GetColumn() + radius);
	for (int row = firstRow; row <= lastRow; ++row) {
		for (int column = firstColumn; column <= lastColumn; ++column) {
			const Position position(row, column);
			if (center.DistanceTo(position) <= radius) {
				positions.push_back(position);
			}
		}
	}
	return positions;
}

bool GameField::AddCellStatus(const Position& position, StatusFactory::Kind kind) {
	Cell* cell = FindCell(position);
	return cell != nullptr && cell->AddStatusKind(kind);
}

bool GameField::HasCellStatuses(const Position& position) const {
	const Cell* cell = FindCell(position);
	return cell != nullptr && cell->GetStatusCount() > 0;
}

bool GameField::PlaceFactory(RobotFactory& factory) {
	const std::vector<Position> occupiedPositions = factory.GetOccupiedPositions();
	for (const Position& position : occupiedPositions) {
		if (!IsFree(position)) {
			return false;
		}
	}
	for (const Position& position : occupiedPositions) {
		SetPassable(position, false);
	}
	factories_.push_back(&factory);
	return true;
}

bool GameField::IsFactoryAt(const Position& position) const {
	return std::any_of(factories_.begin(), factories_.end(),
		[&position](const RobotFactory* factory) { return factory->Occupies(position); });
}

const std::vector<RobotFactory*>& GameField::GetFactories() const {
	return factories_;
}

Robot* GameField::GetRobotAt(const Position& position) const {
	const auto robotIterator = robots_by_position_.find(position);
	return (robotIterator != robots_by_position_.end()) ? robotIterator->second : nullptr;
}

std::vector<Robot*> GameField::GetRobots() const {
	std::vector<Robot*> robots;
	robots.reserve(robots_by_position_.size());
	for (const auto& positionAndRobot : robots_by_position_) {
		robots.push_back(positionAndRobot.second);
	}
	return robots;
}

bool GameField::IsRobotPlaced(const Robot& robot) const {
	return robot_positions_.count(&robot) > 0;
}

std::optional<Position> GameField::FindRobotPosition(const Robot& robot) const {
	const auto positionIterator = robot_positions_.find(&robot);
	if (positionIterator == robot_positions_.end()) {
		return std::nullopt;
	}
	return positionIterator->second;
}

bool GameField::PlaceRobot(Robot& robot, const Position& position) {
	if (!robot.IsAlive() || IsRobotPlaced(robot) || !IsFree(position)) {
		return false;
	}
	robots_by_position_.emplace(position, &robot);
	robot_positions_.emplace(&robot, position);
	return true;
}

bool GameField::MoveRobot(Robot& robot, const Position& targetPosition) {
	const std::optional<Position> currentPosition = FindRobotPosition(robot);
	if (!currentPosition.has_value() || !IsFree(targetPosition)) {
		return false;
	}
	robots_by_position_.erase(*currentPosition);
	robots_by_position_.emplace(targetPosition, &robot);
	robot_positions_.insert_or_assign(&robot, targetPosition);
	FindCell(targetPosition)->ApplyStatusesTo(robot, status_factory_, random_source_);
	return true;
}

bool GameField::RemoveRobot(Robot& robot) {
	const std::optional<Position> currentPosition = FindRobotPosition(robot);
	if (!currentPosition.has_value()) {
		return false;
	}
	robots_by_position_.erase(*currentPosition);
	robot_positions_.erase(&robot);
	return true;
}

void GameField::RemoveDeadRobots() {
	for (auto robotIterator = robots_by_position_.begin();
		robotIterator != robots_by_position_.end();) {
		if (robotIterator->second->IsAlive()) {
			++robotIterator;
			continue;
		}
		robot_positions_.erase(robotIterator->second);
		robotIterator = robots_by_position_.erase(robotIterator);
	}
}

std::size_t GameField::ToCellIndex(const Position& position) const {
	return static_cast<std::size_t>(position.GetRow()) * column_count_ + position.GetColumn();
}

const Cell* GameField::FindCell(const Position& position) const {
	return IsInside(position) ? &cells_[ToCellIndex(position)] : nullptr;
}

Cell* GameField::FindCell(const Position& position) {
	return const_cast<Cell*>(std::as_const(*this).FindCell(position));
}