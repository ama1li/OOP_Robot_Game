#include "ability_set.h"

#include <algorithm>
#include <typeinfo>
#include <utility>

bool AbilitySet::Learn(std::unique_ptr<Ability> ability) {
	if (ability == nullptr || Contains(*ability)) {
		return false;
	}
	abilities_.push_back(std::move(ability));
	return true;
}

bool AbilitySet::Contains(const Ability& ability) const {
	return std::any_of(abilities_.begin(), abilities_.end(),
		[&ability](const std::unique_ptr<Ability>& learnedAbility) {
			return typeid(*learnedAbility) == typeid(ability);
		});
}

std::vector<Ability*> AbilitySet::GetAll() const {
	std::vector<Ability*> abilities;
	for (const std::unique_ptr<Ability>& ability : abilities_) {
		abilities.push_back(ability.get());
	}
	return abilities;
}

std::vector<std::string> AbilitySet::Describe() const {
	std::vector<std::string> descriptions;
	for (const std::unique_ptr<Ability>& ability : abilities_) {
		descriptions.push_back(ability->Describe());
	}
	return descriptions;
}