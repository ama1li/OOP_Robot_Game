#ifndef RANGED_STRIKE_ABILITY_H_
#define RANGED_STRIKE_ABILITY_H_

#include <optional>
#include <string>
#include <vector>

#include "base_ability.h"

class RangedStrikeAbility : public BaseAbility {
public:
	RangedStrikeAbility();

	std::string GetName() const override;
	std::string Describe() const override;
	bool RequiresTarget() const override;
	std::vector<Position> GetValidTargets(const Robot& user, const GameField& field) const override;
	int EvaluateUse(const Robot& user, const GameField& field,
		const std::optional<Position>& target, const Position& approachPosition) const override;
	std::string DescribeUpgrade() const override;

protected:
	bool Activate(Robot& user, GameField& field, const std::optional<Position>& target) override;
	void ApplyUpgrade() override;

private:
	static constexpr int kEnergyCost = 15;
	static constexpr int kInitialDamage = 20;
	static constexpr int kDamageGrowthPerUpgrade = 10;
	static constexpr int kRange = 3;
	static constexpr int kBurningTurns = 3;

	int damage_;
};

#endif