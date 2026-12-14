#ifndef GAME_RENDERER_H_
#define GAME_RENDERER_H_

#include <functional>
#include <map>
#include <ostream>
#include <optional>
#include <string>
#include <vector>

#include "ability_executor.h"
#include "cell_highlighter.h"
#include "game_field.h"
#include "position.h"
#include "robot_mover.h"
#include "visual_style.h"

class Ability;
class Robot;
class RobotFactory;

class GameRenderer {
public:
	GameRenderer(const GameField& field, const Robot& playerRobot, std::ostream& output,
		const VisualStyle& style = VisualStyle());

	void RenderField() const;
	void SetFrameHook(std::function<void()> hook) {
		frame_hook_ = std::move(hook);
	}
	// Switches the way the field is shown (for example, enemies or impassable cells are highlighted).
	void SwitchViewMode();

	void ShowMessage(const std::string& message) const;
	void ShowMoveResult(RobotMover::MoveResult moveResult) const;
	void ShowAbilityResult(AbilityExecutor::Result result) const;
	// A numbered list of options, starting from 1.
	void ShowMenu(const std::string& title, const std::vector<std::string>& options) const;
	void ShowTargets(const std::vector<Position>& targets) const;

	// Reports what a computer-controlled robot did, so that the player can follow the turn.
	// Only a used ability or one blocked by an overload is reported.
	void ShowAbilityUse(const Robot& user, const Ability& ability,
		const std::optional<Position>& target, AbilityExecutor::Result result) const;
	void ShowRobotMove(const Robot& robot, const Position& newPosition) const;
	void ShowRobotInteraction(const Robot& actor, const Robot& target, int targetHealthBefore) const;
	void ShowRobotStatuses(const Robot& robot) const;
	// The damage is the one dealt by the statuses; the health shows how much of it got through.
	void ShowStatusDamage(const Robot& robot, int damage, int healthBefore) const;

private:
	std::function<void()> frame_hook_;
	// To add a move result, add an enum value and one line to this table.
	static const std::map<RobotMover::MoveResult, std::string> kMoveResultMessages;

	static const std::map<AbilityExecutor::Result, std::string> kAbilityResultMessages;

	// Shows the message that belongs to the result, or a stub if the result has no message.
	template <typename Result>
	void ShowResultMessage(const std::map<Result, std::string>& messages, Result result) const;

	char GetCellSymbol(const Position& position) const;
	char GetStatusMarker(const Position& position) const;
	std::string DescribeList(const std::string& label, const std::vector<std::string>& items) const;
	std::string JoinTexts(const std::vector<std::string>& texts) const;
	std::string DescribePosition(const Position& position) const;
	char GetRobotSymbol(const Robot& robot) const;
	std::string DescribeRobot(const Robot& robot) const;
	std::string DescribeFactory(const RobotFactory& factory) const;

	const GameField& field_;
	const Robot& player_robot_;
	std::ostream& output_;
	CellHighlighter cell_highlighter_;
	VisualStyle style_;
};

#endif

