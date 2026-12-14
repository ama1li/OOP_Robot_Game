#ifndef VISUAL_STYLE_H_
#define VISUAL_STYLE_H_

#include <array>
#include "cell_highlighter.h"
#include <string>

class VisualStyle {
public:
	// Entity keys: plain, wall, factory, player, enemy, ally, status, 2..9.
	VisualStyle();
	bool Load(const std::string& path);
	char Symbol(int mode, char entity) const;
	std::string Paint(int mode, char entity, bool highlighted) const;
private:
	static constexpr int kModeCount = static_cast<int>(CellHighlighter::Mode::kCount);
	static constexpr int kEntityCount = 15;
	using Symbols = std::array<char, kEntityCount>;
	using Colors = std::array<int, kEntityCount>;
	int EntityIndex(char entity) const;
	std::array<Symbols, kModeCount> symbols_;
	std::array<Colors, kModeCount> colors_;
};

#endif

