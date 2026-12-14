#include "cell_highlighter.h"

#include <iterator>

#include "robot.h"

const std::map<CellHighlighter::Mode, std::string> CellHighlighter::kModeNames = {
	{ Mode::kStandard, "standard" },
	{ Mode::kEnemies, "enemies highlighted" },
	{ Mode::kImpassableCells, "impassable cells highlighted" },
	{ Mode::kStatusCells, "cells with statuses highlighted" }
};

const std::map<CellHighlighter::Mode, CellHighlighter::Rule> CellHighlighter::kRules = {
	{ Mode::kEnemies, &CellHighlighter::HasEnemy },
	{ Mode::kImpassableCells, &CellHighlighter::IsImpassable },
	{ Mode::kStatusCells, &CellHighlighter::HasStatuses }
};

CellHighlighter::CellHighlighter(const GameField& field, const Robot& playerRobot)
	: field_(field),
	player_robot_(playerRobot),
	mode_(Mode::kStandard) {
}

void CellHighlighter::SwitchMode() {
	const auto currentModeIterator = kModeNames.find(mode_);
	auto nextModeIterator = (currentModeIterator == kModeNames.end())
		? kModeNames.begin() : std::next(currentModeIterator);
	if (nextModeIterator == kModeNames.end()) {
		nextModeIterator = kModeNames.begin();
	}
	mode_ = nextModeIterator->first;
}

std::string CellHighlighter::DescribeMode() const {
	const auto modeNameIterator = kModeNames.find(mode_);
	return (modeNameIterator != kModeNames.end()) ? modeNameIterator->second : "unknown";
}

bool CellHighlighter::HasEnemy(const Position& position) const {
	const Robot* robot = field_.GetRobotAt(position);
	return robot != nullptr && robot->IsEnemyOf(player_robot_);
}

bool CellHighlighter::IsImpassable(const Position& position) const {
	return !field_.IsPassable(position);
}

bool CellHighlighter::HasStatuses(const Position& position) const {
	return field_.HasCellStatuses(position);
}

bool CellHighlighter::IsHighlighted(const Position& position) const {
	const auto ruleIterator = kRules.find(mode_);
	return ruleIterator != kRules.end() && (this->*(ruleIterator->second))(position);
}
