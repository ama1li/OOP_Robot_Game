#include "ranged_strike_ability.h"

#include "burning_status.h"
#include "game_field.h"
#include "robot.h"

RangedStrikeAbility::RangedStrikeAbility()
	: BaseAbility(kEnergyCost),
	damage_(kInitialDamage) {
}

std::string RangedStrikeAbility::GetName() const {
	return "Ranged strike";
}

std::string RangedStrikeAbility::Describe() const {
	return DescribeWithDetails("damage " + std::to_string(damage_) + ", range "
		+ std::to_string(kRange) + ", burning " + std::to_string(kBurningTurns) + " turns");
}

bool RangedStrikeAbility::RequiresTarget() const {
	return true;
}

std::vector<Position> RangedStrikeAbility::GetValidTargets(const Robot& user,
	const GameField& field) const {
	std::vector<Position> targets;
	for (const Robot* robot : FindOtherRobotsInRadius(user, field, kRange)) {
		const std::optional<Position> robotPosition = field.FindRobotPosition(*robot);
		if (robotPosition.has_value()) {
			targets.push_back(*robotPosition);
		}
	}
	return targets;
}

int RangedStrikeAbility::EvaluateUse(const Robot& user, const GameField& field,
	const std::optional<Position>& target, const Position&) const {
	if (!target.has_value()) {
		return 0;
	}
	const Robot* victim = field.GetRobotAt(*target);
	return (victim != nullptr) ? EstimateDamageBenefit(user, *victim, damage_) : 0;
}

std::string RangedStrikeAbility::DescribeUpgrade() const {
	return DescribeChange("damage", damage_, damage_ + kDamageGrowthPerUpgrade);
}

bool RangedStrikeAbility::Activate(Robot& user, GameField& field,
	const std::optional<Position>& target) {
	Robot* victim = field.GetRobotAt(*target);
	if (victim == nullptr) {
		return false;
	}
	user.InflictDamage(*victim, damage_);
	if (victim->IsAlive()) {
		victim->GetStatuses().Add(std::make_unique<BurningStatus>(kBurningTurns));
	}
	field.RemoveDeadRobots();
	return true;
}

void RangedStrikeAbility::ApplyUpgrade() {
	damage_ += kDamageGrowthPerUpgrade;
}