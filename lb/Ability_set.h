#ifndef ABILITY_SET_H_
#define ABILITY_SET_H_

#include <memory>
#include <string>
#include <vector>

#include "ability.h"

class AbilitySet { 
public:
	bool Learn(std::unique_ptr<Ability> ability); 
	bool Contains(const Ability& ability) const; 

	std::vector<Ability*> GetAll() const; 
	std::vector<std::string> Describe() const;

private:
	std::vector<std::unique_ptr<Ability>> abilities_; 
};

#endif