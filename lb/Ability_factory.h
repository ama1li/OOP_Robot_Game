#ifndef ABILITY_FACTORY_H_
#define ABILITY_FACTORY_H_

#include <memory>
#include <vector>

#include "ability.h"
#include "kind_registry.h"

class RandomSource;

class AbilityFactory {
public:
	enum class Kind {
		kAreaStrike, 
		kRangedStrike, 
		kHeal,
		kTeleport 
	};

	AbilityFactory();
	std::unique_ptr<Ability> Create(Kind kind) const; 
	std::vector<Kind> GetAllKinds() const; 
	std::unique_ptr<Ability> CreateRandomEnemyAbility(RandomSource& randomSource) const;

private:
	KindRegistry<Kind, Ability> registry_; 
	std::vector<Kind> enemy_kinds_; 
};

#endif