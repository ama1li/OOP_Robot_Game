#ifndef ABILITY_EXECUTOR_H_
#define ABILITY_EXECUTOR_H_

#include <optional>

#include "game_field.h"
#include "position.h"
class Ability;
class Robot;
class AbilityExecutor {
public:
	enum class Result { 
		kUsed, 
		kNotEnoughEnergy, 
		kBlockedByOverload, 
		kCannotUse 
	};

	explicit AbilityExecutor(GameField& field); 

	Result UseAbility(Robot& user, Ability& ability, const std::optional<Position>& target) const; 

private:
	GameField& field_;
};

#endif
