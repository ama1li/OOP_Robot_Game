#ifndef AREA_STRIKE_ABILITY_H_
#define AREA_STRIKE_ABILITY_H_

#include <optional>
#include <string>

#include "base_ability.h"
class AreaStrikeAbility : public BaseAbility {
public:
	AreaStrikeAbility();

	std::string GetName() const override;
	std::string Describe() const override;
	int EvaluateUse(const Robot& user, const GameField& field,
		const std::optional<Position>& target, const Position& approachPosition) const override; 
	std::string DescribeUpgrade() const override;

protected:
	bool Activate(Robot& user, GameField& field, const std::optional<Position>& target) override;
	void ApplyUpgrade() override;

private:
	static constexpr int kEnergyCost = 20;
	static constexpr int kDamage = 15;
	static constexpr int kInitialRadius = 1;
	static constexpr int kRadiusGrowthPerUpgrade = 1;

	int radius_;
};

#endif