#ifndef TELEPORT_ABILITY_H_
#define TELEPORT_ABILITY_H_

#include <optional>
#include <string>
#include <vector>

#include "base_ability.h"

class TeleportAbility : public BaseAbility {
public:
	TeleportAbility();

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
	static constexpr int kInitialEnergyCost = 20;
	static constexpr int kEnergyCostReductionPerUpgrade = 5;
	static constexpr int kRange = 5;
};

#endif