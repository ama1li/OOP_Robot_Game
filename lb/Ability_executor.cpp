#include "ability_executor.h"

#include "ability.h"
#include "robot.h"

AbilityExecutor::AbilityExecutor(GameField& field)
	: field_(field) {
}

AbilityExecutor::Result AbilityExecutor::UseAbility(Robot& user, Ability& ability,
	const std::optional<Position>& target) const {
	if (!ability.CanUse(user, field_, target)) {
		return Result::kCannotUse;
	}
	if (user.GetEnergy() < ability.GetEnergyCost()) {
		return Result::kNotEnoughEnergy;
	}
	if (user.GetStatuses().BlockAbilityUse()) {
		return Result::kBlockedByOverload;
	}
	if (!ability.Use(user, field_, target)) {
		return Result::kCannotUse;
	}
	user.SpendEnergy(ability.GetEnergyCost());
	return Result::kUsed;
}