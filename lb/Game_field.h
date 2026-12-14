#ifndef GAME_FIELD_H_
#define GAME_FIELD_H_

#include <cstddef>
#include <map>
#include <optional>
#include <vector>

#include "cell.h"
#include "position.h"
#include "status_factory.h"

class RandomSource;
class Robot;
class RobotFactory;

class GameField {
public:
	static constexpr int kMinimumSideLength = 2;
	static constexpr int kMaximumSideLength = 50;
	static constexpr int kOutsideMovementCost = 0;
	GameField(int rowCount, int columnCount, RandomSource& randomSource);

	int GetRowCount() const;
	int GetColumnCount() const;

	bool IsInside(const Position& position) const;

	bool IsPassable(const Position& position) const;
	bool IsFree(const Position& position) const;
	bool SetPassable(const Position& position, bool isPassable);
	int GetMovementCost(const Position& position) const;
	bool SetMovementCost(const Position& position, int movementCost);
	std::vector<Position> FindPositionsInRadius(const Position& center, int radius) const;
	bool AddCellStatus(const Position& position, StatusFactory::Kind kind);
	bool HasCellStatuses(const Position& position) const;

	bool PlaceFactory(RobotFactory& factory);
	bool IsFactoryAt(const Position& position) const;
	const std::vector<RobotFactory*>& GetFactories() const;

	Robot* GetRobotAt(const Position& position) const;

	std::vector<Robot*> GetRobots() const;

	bool IsRobotPlaced(const Robot& robot) const;
	std::optional<Position> FindRobotPosition(const Robot& robot) const;
	bool PlaceRobot(Robot& robot, const Position& position);
	bool MoveRobot(Robot& robot, const Position& targetPosition);
	bool RemoveRobot(Robot& robot);
	void RemoveDeadRobots();

private:
	std::size_t ToCellIndex(const Position& position) const;
	Cell* FindCell(const Position& position);
	const Cell* FindCell(const Position& position) const;

	int row_count_;
	int column_count_;
	RandomSource& random_source_;
	StatusFactory status_factory_;
	std::vector<Cell> cells_;
	std::map<Position, Robot*> robots_by_position_;
	std::map<const Robot*, Position> robot_positions_;
	std::vector<RobotFactory*> factories_;
};

#endif