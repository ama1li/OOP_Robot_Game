#ifndef CELL_H_
#define CELL_H_

#include <array>
#include <cstddef>
#include <cstdint>

#include "status_factory.h"

class RandomSource;
class Robot;

class Cell {
public:
	static constexpr int kMinimumMovementCost = 1;
	static constexpr int kMaximumMovementCost = 9;
	static constexpr int kMaximumStatusCount = 2;

	explicit Cell(bool isPassable = true);

	bool IsPassable() const;
	void SetPassable(bool isPassable);

	int GetMovementCost() const;
	bool SetMovementCost(int movementCost);

	std::size_t GetStatusCount() const;
	bool AddStatusKind(StatusFactory::Kind kind);
	void ApplyStatusesTo(Robot& robot, const StatusFactory& statusFactory, RandomSource& randomSource);

private:
	bool ContainsStatusKind(StatusFactory::Kind kind) const;
	void RemoveStatusKindAt(std::size_t index);

	bool is_passable_;
	std::uint8_t movement_cost_;
	std::uint8_t status_count_;
	std::array<StatusFactory::Kind, kMaximumStatusCount> status_kinds_;
};

#endif