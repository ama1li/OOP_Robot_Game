#include "save_system.h"
#include "level_validator.h"
#include <fstream>
#include <iomanip>
#include <set>
#include <filesystem>

bool SaveSystem::Save(const SaveData& data, const std::string& path) const {
	std::ofstream file(path + ".tmp");
	file << "ROBOT_REPLAY_2\n" << data.seed << ' ' << data.mode << '\n';
	file << data.keys.size() << '\n';
	for (const auto& entry : data.keys) {
		file << static_cast<int>(entry.first) << ' ' << static_cast<int>(entry.second) << '\n';
	}
	file << data.layouts.size() << '\n';
	for (const auto& layout : data.layouts) {
		file << std::quoted(layout) << '\n';
	}
	file << data.inputs.size() << '\n';
	for (const auto& input : data.inputs) {
		file << std::quoted(input) << '\n';
	}
	file.close();
	if (!file) {
		return false;
	}
	std::error_code error;
	std::filesystem::rename(path + ".tmp", path, error);
	if (error) {
		std::error_code cleanupError;
		std::filesystem::remove(path + ".tmp", cleanupError);
	}
	return !error;
}

std::optional<SaveData> SaveSystem::Load(const std::string& path) const {
	std::ifstream file(path);
	SaveData data;
	std::string magic;
	std::size_t count;
	if (!(file >> magic >> data.seed >> data.mode >> count) || magic != "ROBOT_REPLAY_2" || data.mode < 1
		|| data.mode > 3 || count != static_cast<std::size_t>(ConsoleInputReader::Command::kCount)) {
		return std::nullopt;
	}
	std::set<int> commands;
	for (std::size_t i = 0; i < count; ++i) {
		int key, command;
		if (!(file >> key >> command) || !ConsoleInputReader::IsValidKey(key) || command < 0
			|| command >= static_cast<int>(ConsoleInputReader::Command::kCount) || !commands.insert(command).second
			|| !data.keys.emplace(static_cast<char>(key), static_cast<ConsoleInputReader::Command>(command)).second) {
			return std::nullopt;
		}
	}
	if (!(file >> count) || count > 100 || (data.mode == 1 ? count == 0 : count != 0)) {
		return std::nullopt;
	}
	for (std::size_t i = 0; i < count; ++i) {
		std::string layout;
		if (!(file >> std::quoted(layout)) || !LevelValidator().IsValid(layout)) {
			return std::nullopt;
		}
		data.layouts.push_back(layout);
	}
	if (!(file >> count) || count > 100000) {
		return std::nullopt;
	}
	for (std::size_t i = 0; i < count; ++i) {
		std::string line;
		if (!(file >> std::quoted(line)) || line.size() > 1024) {
			return std::nullopt;
		}
		data.inputs.push_back(line);
	}
	file >> std::ws;
	if (!file.eof()) {
		return std::nullopt;
	}
	return data;
}
