#include "heal_ability.h"

#include <algorithm>

#include "robot.h"
#include "shield_status.h"

HealAbility::HealAbility()
	: BaseAbility(kEnergyCost),
	heal_amount_(kInitialHealAmount) {
}

std::string HealAbility::GetName() const {
	return "Heal";
}

std::string HealAbility::Describe() const {
	return DescribeWithDetails("heal " + std::to_string(heal_amount_) + ", excess becomes a shield");
}

int HealAbility::EvaluateUse(const Robot& user, const GameField&,
	const std::optional<Position>&, const Position&) const {
	return std::min(heal_amount_, user.GetMaximumHealth() - user.GetHealth());
}

std::string HealAbility::DescribeUpgrade() const {
	return DescribeChange("heal", heal_amount_, heal_amount_ + kHealGrowthPerUpgrade);
}

bool HealAbility::Activate(Robot& user, GameField&, const std::optional<Position>&) {
	const int restoredHealth = user.RestoreHealth(heal_amount_);
	const int excessHealing = heal_amount_ - restoredHealth;
	if (excessHealing > 0) {
		user.GetStatuses().Add(std::make_unique<ShieldStatus>(excessHealing));
	}
	return true;
}

void HealAbility::ApplyUpgrade() {
	heal_amount_ += kHealGrowthPerUpgrade;
}