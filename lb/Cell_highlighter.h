#ifndef CELL_HIGHLIGHTER_H_
#define CELL_HIGHLIGHTER_H_

#include <map>
#include <string>

#include "game_field.h"
#include "position.h"

class Robot;

// Decides which cells are highlighted in the current view mode.
class CellHighlighter {
public:
	enum class Mode {
		kStandard,
		kEnemies,
		kImpassableCells,
		kStatusCells,
		kCount
	};

	CellHighlighter(const GameField& field, const Robot& playerRobot);

	// Switches to the next mode; after the last one the standard mode comes again.
	void SwitchMode();
	std::string DescribeMode() const;

	Mode GetMode() const {
		return mode_;
	}
	bool IsHighlighted(const Position& position) const;

private:
	using Rule = bool (CellHighlighter::*)(const Position&) const;



	// To add a mode, add an enum value, its name and (unless nothing is highlighted) its rule.
	static const std::map<Mode, std::string> kModeNames;
	static const std::map<Mode, Rule> kRules;

	bool HasEnemy(const Position& position) const;
	bool IsImpassable(const Position& position) const;
	bool HasStatuses(const Position& position) const;
	const GameField& field_;
	const Robot& player_robot_;
	Mode mode_;
};

#endif
