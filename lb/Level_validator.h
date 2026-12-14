#ifndef LEVEL_VALIDATOR_H_
#define LEVEL_VALIDATOR_H_

#include <string>

class LevelValidator {
public:
	bool IsValid(const std::string& layout) const;
};

#endif