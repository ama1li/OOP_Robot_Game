#include "teleport_ability.h"

#include <algorithm>

#include "game_field.h"
#include "robot.h"

TeleportAbility::TeleportAbility()
	: BaseAbility(kInitialEnergyCost) {
}

std::string TeleportAbility::GetName() const {
	return "Teleport";
}

std::string TeleportAbility::Describe() const {
	return DescribeWithDetails("range " + std::to_string(kRange));
}

bool TeleportAbility::RequiresTarget() const {
	return true;
}

std::vector<Position> TeleportAbility::GetValidTargets(const Robot& user,
	const GameField& field) const {
	std::vector<Position> targets;
	const std::optional<Position> userPosition = field.FindRobotPosition(user);
	if (!userPosition.has_value()) {
		return targets;
	}
	for (const Position& position : field.FindPositionsInRadius(*userPosition, kRange)) {
		if (field.IsFree(position)) {
			targets.push_back(position);
		}
	}
	return targets;
}

int TeleportAbility::EvaluateUse(const Robot& user, const GameField& field,
	const std::optional<Position>& target, const Position& approachPosition) const {
	const std::optional<Position> userPosition = field.FindRobotPosition(user);
	if (!target.has_value() || !userPosition.has_value()) {
		return 0;
	}
	return userPosition->DistanceTo(approachPosition) - target->DistanceTo(approachPosition);
}

std::string TeleportAbility::DescribeUpgrade() const {
	const int reducedEnergyCost = std::max(kMinimumEnergyCost,
		GetEnergyCost() - kEnergyCostReductionPerUpgrade);
	return DescribeChange("energy", GetEnergyCost(), reducedEnergyCost);
}

bool TeleportAbility::Activate(Robot& user, GameField& field, const std::optional<Position>& target) {
	return field.MoveRobot(user, *target);
}

void TeleportAbility::ApplyUpgrade() {
	ReduceEnergyCost(kEnergyCostReductionPerUpgrade);
}