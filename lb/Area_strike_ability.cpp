#include "area_strike_ability.h"

#include "game_field.h"
#include "overload_status.h"
#include "robot.h"

AreaStrikeAbility::AreaStrikeAbility()
	: BaseAbility(kEnergyCost),
	radius_(kInitialRadius) {
}

std::string AreaStrikeAbility::GetName() const {
	return "Area strike";
}

std::string AreaStrikeAbility::Describe() const {
	return DescribeWithDetails("damage " + std::to_string(kDamage) + ", radius "
		+ std::to_string(radius_) + ", overloads");
}

int AreaStrikeAbility::EvaluateUse(const Robot& user, const GameField& field,
	const std::optional<Position>&, const Position&) const {
	int benefit = 0;
	for (const Robot* victim : FindOtherRobotsInRadius(user, field, radius_)) {
		benefit += EstimateDamageBenefit(user, *victim, kDamage);
	}
	return benefit;
}

std::string AreaStrikeAbility::DescribeUpgrade() const {
	return DescribeChange("radius", radius_, radius_ + kRadiusGrowthPerUpgrade);
}

bool AreaStrikeAbility::Activate(Robot& user, GameField& field, const std::optional<Position>&) {
	for (Robot* victim : FindOtherRobotsInRadius(user, field, radius_)) {
		user.InflictDamage(*victim, kDamage);
		if (victim->IsAlive()) {
			victim->GetStatuses().Add(std::make_unique<OverloadStatus>());
		}
	}
	field.RemoveDeadRobots();
	return true;
}

void AreaStrikeAbility::ApplyUpgrade() {
	radius_ += kRadiusGrowthPerUpgrade;
}