#ifndef ABILITY_H_
#define ABILITY_H_

#include <optional>
#include <string>
#include <vector>

#include "position.h"
class GameField;
class Robot;
class Ability {
public:
	virtual ~Ability() = 0;
	virtual std::string GetName() const = 0; 
	virtual std::string Describe() const = 0; 
	virtual int GetEnergyCost() const = 0; 
	virtual bool RequiresTarget() const = 0; 
	virtual std::vector<Position> GetValidTargets(const Robot& user, const GameField& field) const = 0; 
	virtual bool CanUse(const Robot& user, const GameField& field, 
		const std::optional<Position>& target) const = 0; 
	virtual int EvaluateUse(const Robot& user, const GameField& field,
		const std::optional<Position>& target, const Position& approachPosition) const = 0; 
	virtual bool Use(Robot& user, GameField& field, const std::optional<Position>& target) = 0; 
	virtual bool CanUpgrade() const = 0; 
	virtual bool Upgrade() = 0;
	virtual std::string DescribeUpgrade() const = 0;
};

#endif