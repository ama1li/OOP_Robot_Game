#ifndef BASE_ABILITY_H_
#define BASE_ABILITY_H_

#include <optional>
#include <string>
#include <vector>

#include "ability.h"

class BaseAbility : public Ability {
public:
	static constexpr int kMinimumEnergyCost = 1;
	static constexpr int kMaximumUpgradeLevel = 3;

	int GetEnergyCost() const override; 

	bool RequiresTarget() const override; 
	std::vector<Position> GetValidTargets(const Robot& user, const GameField& field) const override;
	bool CanUse(const Robot& user, const GameField& field,
		const std::optional<Position>& target) const override; 
	bool Use(Robot& user, GameField& field, const std::optional<Position>& target) final;

	bool CanUpgrade() const override;
	bool Upgrade() final;

protected:
	explicit BaseAbility(int energyCost);
	void ReduceEnergyCost(int amount); 

	std::string DescribeWithDetails(const std::string& details) const;
	std::string DescribeChange(const std::string& label, int before, int after) const;

	std::vector<Robot*> FindOtherRobotsInRadius(const Robot& user, const GameField& field,
		int radius) const; 
	int EstimateDamageBenefit(const Robot& user, const Robot& victim, int damage) const;

	virtual bool Activate(Robot& user, GameField& field, const std::optional<Position>& target) = 0;
	virtual void ApplyUpgrade() = 0;

private:
	int energy_cost_; 
	int upgrade_level_; 
};

#endif