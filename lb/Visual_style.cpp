#include "visual_style.h"

#include <fstream>
#include <set>
#include <utility>

VisualStyle::VisualStyle() {
	for (int mode = 0; mode < kModeCount; ++mode) {
		symbols_[mode] = { '.', '#', 'F', 'P', 'E', 'A', '*', '2', '3', '4', '5', '6', '7', '8', '9' };
		colors_[mode].fill(0);
	}
}

int VisualStyle::EntityIndex(char entity) const {
	const std::string entities = ".#FPEA*23456789";
	const auto index = entities.find(entity);
	return index == std::string::npos ? -1 : static_cast<int>(index);
}

bool VisualStyle::Load(const std::string& path) {
	std::ifstream file(path);
	VisualStyle candidate;
	std::set<std::pair<int, int>> assigned;
	std::set<std::pair<int, char>> symbols;
	int mode, color;
	std::string entity, symbol;
	while (file >> std::ws && file.peek() != std::char_traits<char>::eof()) {
		if (!(file >> mode >> entity >> symbol >> color)) {
			return false;
		}
		if (mode < 0 || mode >= kModeCount || entity.size() != 1 || symbol.size() != 1
			|| symbol[0] < 33 || symbol[0] > 126 || (color != 0 && (color < 30 || color > 37))) {
			return false;
		}
		const int index = EntityIndex(entity[0]);
		if (index < 0 || !assigned.emplace(mode, index).second || !symbols.emplace(mode, symbol[0]).second) {
			return false;
		}
		candidate.symbols_[mode][index] = symbol[0];
		candidate.colors_[mode][index] = color;
	}
	if (!file.eof() || assigned.size() != kModeCount * kEntityCount) {
		return false;
	}
	*this = candidate;
	return true;
}

char VisualStyle::Symbol(int mode, char entity) const {
	const int index = EntityIndex(entity);
	return mode >= 0 && mode < kModeCount && index >= 0 ? symbols_[mode][index] : entity;
}

std::string VisualStyle::Paint(int mode, char entity, bool highlighted) const {
	const int index = EntityIndex(entity);
	const int color = mode >= 0 && mode < kModeCount && index >= 0 ? colors_[mode][index] : 0;
	const std::string symbol(1, Symbol(mode, entity));
	if (color == 0 && !highlighted) {
		return symbol;
	}
	return "\x1b[" + std::to_string(color == 0 ? 30 : color)
		+ (highlighted ? ";43m" : "m") + symbol + "\x1b[0m";
}

