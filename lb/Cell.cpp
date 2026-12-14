#include "cell.h"

#include <algorithm>

#include "random_source.h"
#include "robot.h"

Cell::Cell(bool isPassable)
	: is_passable_(isPassable),
	movement_cost_(kMinimumMovementCost),
	status_count_(0),
	status_kinds_{} {
}

bool Cell::IsPassable() const {
	return is_passable_;
}

void Cell::SetPassable(bool isPassable) {
	is_passable_ = isPassable;
}

int Cell::GetMovementCost() const {
	return movement_cost_;
}

bool Cell::SetMovementCost(int movementCost) {
	if (movementCost < kMinimumMovementCost || movementCost > kMaximumMovementCost) {
		return false;
	}
	movement_cost_ = static_cast<std::uint8_t>(movementCost);
	return true;
}

std::size_t Cell::GetStatusCount() const {
	return status_count_;
}

bool Cell::AddStatusKind(StatusFactory::Kind kind) {
	if (status_count_ >= kMaximumStatusCount || ContainsStatusKind(kind)) {
		return false;
	}
	status_kinds_[status_count_] = kind;
	++status_count_;
	return true;
}

void Cell::ApplyStatusesTo(Robot& robot, const StatusFactory& statusFactory,
	RandomSource& randomSource) {
	if (status_count_ == 0) {
		return;
	}
	for (std::size_t index = 0; index < status_count_; ++index) {
		robot.GetStatuses().Add(statusFactory.Create(status_kinds_[index]));
	}
	RemoveStatusKindAt(static_cast<std::size_t>(randomSource.NextInt(0, status_count_ - 1)));
}

bool Cell::ContainsStatusKind(StatusFactory::Kind kind) const {
	return std::find(status_kinds_.begin(), status_kinds_.begin() + status_count_, kind)
		!= status_kinds_.begin() + status_count_;
}

void Cell::RemoveStatusKindAt(std::size_t index) {
	status_kinds_[index] = status_kinds_[status_count_ - 1];
	--status_count_;
}