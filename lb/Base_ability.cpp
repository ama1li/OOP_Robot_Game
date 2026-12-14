#include "base_ability.h"

#include <algorithm>

#include "game_field.h"
#include "robot.h"

BaseAbility::BaseAbility(int energyCost)
	: energy_cost_(std::max(kMinimumEnergyCost, energyCost)),
	upgrade_level_(0) {
}

int BaseAbility::GetEnergyCost() const {
	return energy_cost_;
}

bool BaseAbility::RequiresTarget() const {
	return false;
}

std::vector<Position> BaseAbility::GetValidTargets(const Robot&, const GameField&) const {
	return {};
}

bool BaseAbility::CanUse(const Robot& user, const GameField& field,
	const std::optional<Position>& target) const {
	if (!user.IsAlive()) {
		return false;
	}
	if (!RequiresTarget()) {
		return true;
	}
	if (!target.has_value()) {
		return false;
	}
	const std::vector<Position> validTargets = GetValidTargets(user, field);
	return std::find(validTargets.begin(), validTargets.end(), *target) != validTargets.end();
}

bool BaseAbility::Use(Robot& user, GameField& field, const std::optional<Position>& target) {
	return CanUse(user, field, target) && Activate(user, field, target);
}

bool BaseAbility::CanUpgrade() const {
	return upgrade_level_ < kMaximumUpgradeLevel;
}

bool BaseAbility::Upgrade() {
	if (!CanUpgrade()) {
		return false;
	}
	ApplyUpgrade();
	++upgrade_level_;
	return true;
}

void BaseAbility::ReduceEnergyCost(int amount) {
	energy_cost_ = std::max(kMinimumEnergyCost, energy_cost_ - amount);
}

std::string BaseAbility::DescribeWithDetails(const std::string& details) const {
	return GetName() + " (" + details + ", energy " + std::to_string(energy_cost_) + ")";
}

std::string BaseAbility::DescribeChange(const std::string& label, int before, int after) const {
	return label + " " + std::to_string(before) + " -> " + std::to_string(after);
}

std::vector<Robot*> BaseAbility::FindOtherRobotsInRadius(const Robot& user, const GameField& field,
	int radius) const {
	std::vector<Robot*> robots;
	const std::optional<Position> userPosition = field.FindRobotPosition(user);
	if (!userPosition.has_value()) {
		return robots;
	}
	for (const Position& position : field.FindPositionsInRadius(*userPosition, radius)) {
		Robot* robot = field.GetRobotAt(position);
		if (robot != nullptr && robot != &user) {
			robots.push_back(robot);
		}
	}
	return robots;
}

int BaseAbility::EstimateDamageBenefit(const Robot& user, const Robot& victim, int damage) const {
	const int effectiveDamage = std::min(damage, victim.GetHealth());
	return user.IsEnemyOf(victim) ? effectiveDamage : -effectiveDamage;
}