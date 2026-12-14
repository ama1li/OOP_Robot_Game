#ifndef SAVE_SYSTEM_H_
#define SAVE_SYSTEM_H_

#include "save_data.h"
#include <optional>

class SaveSystem {
public:
	bool Save(const SaveData& data, const std::string& path) const;
	std::optional<SaveData> Load(const std::string& path) const;
};

#endif
