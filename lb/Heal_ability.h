#ifndef HEAL_ABILITY_H_
#define HEAL_ABILITY_H_

#include <optional>
#include <string>

#include "base_ability.h"

class HealAbility : public BaseAbility {
public:
	HealAbility();

	std::string GetName() const override;
	std::string Describe() const override;
	int EvaluateUse(const Robot& user, const GameField& field,
		const std::optional<Position>& target, const Position& approachPosition) const override;
	std::string DescribeUpgrade() const override;

protected:
	bool Activate(Robot& user, GameField& field, const std::optional<Position>& target) override;
	void ApplyUpgrade() override;

private:
	static constexpr int kEnergyCost = 10;
	static constexpr int kInitialHealAmount = 25;
	static constexpr int kHealGrowthPerUpgrade = 15;

	int heal_amount_;
};

#endif
