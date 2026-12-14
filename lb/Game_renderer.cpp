#include "game_renderer.h"

#include <sstream>

#include "ability.h"
#include "robot.h"
#include "robot_factory.h"

const std::map<RobotMover::MoveResult, std::string> GameRenderer::kMoveResultMessages = {
	{ RobotMover::MoveResult::kMoved, "Moved." },
	{ RobotMover::MoveResult::kBlocked, "The way is blocked." },
	{ RobotMover::MoveResult::kInteracted, "Interacted with another robot." },
	{ RobotMover::MoveResult::kNotEnoughEnergy, "Not enough energy for this action." },
	{ RobotMover::MoveResult::kMovementBlocked, "You cannot move: a status forbids it." },
	{ RobotMover::MoveResult::kInvalidAction, "This action is not possible." }
};

const std::map<AbilityExecutor::Result, std::string> GameRenderer::kAbilityResultMessages = {
	{ AbilityExecutor::Result::kUsed, "Ability used." },
	{ AbilityExecutor::Result::kNotEnoughEnergy, "Not enough energy for this ability." },
	{ AbilityExecutor::Result::kBlockedByOverload, "Overload: the ability was not activated." },
	{ AbilityExecutor::Result::kCannotUse, "The ability cannot be used this way." }
};

GameRenderer::GameRenderer(const GameField& field, const Robot& playerRobot,
	std::ostream& output, const VisualStyle& style)
	: field_(field),
	player_robot_(playerRobot),
	output_(output),
	cell_highlighter_(field, playerRobot), style_(style) {
}

void GameRenderer::RenderField() const {
	if (frame_hook_) {
		frame_hook_();
	}
	output_ << '\n';
	for (int row = 0; row < field_.GetRowCount(); ++row) {
		for (int column = 0; column < field_.GetColumnCount(); ++column) {
			const Position position(row, column);
			const int mode = static_cast<int>(cell_highlighter_.GetMode());
			const bool highlighted = cell_highlighter_.IsHighlighted(position);
			output_ << style_.Paint(mode, GetCellSymbol(position), highlighted);
			output_ << style_.Paint(mode, GetStatusMarker(position), highlighted);
		}
		output_ << '\n';
	}
	const int mode = static_cast<int>(cell_highlighter_.GetMode());
	output_ << style_.Symbol(mode, '#') << " wall, " << style_.Symbol(mode, 'F') << " factory, "
		<< style_.Symbol(mode, '.') << " plain, " << style_.Symbol(mode, 'P') << " player, "
		<< style_.Symbol(mode, 'E') << " enemy, " << style_.Symbol(mode, 'A') << " ally, "
		<< style_.Symbol(mode, '*') << " cell with statuses.\n";
	output_ << "Terrain movement cost: ";
	bool standard = true;
	for (char cost = '2'; cost <= '9'; ++cost) {
		standard = standard && style_.Symbol(mode, cost) == cost;
	}
	if (standard) {
		output_ << "2-9";
	}
	else {
		for (char cost = '2'; cost <= '9'; ++cost) {
			output_ << style_.Symbol(mode, cost) << '=' << cost << ' ';
		}
	}
	output_ << '\n';
	output_ << "View mode: " << cell_highlighter_.DescribeMode() << '\n';
	for (const Robot* robot : field_.GetRobots()) {
		output_ << DescribeRobot(*robot) << '\n';
	}
	for (const RobotFactory* factory : field_.GetFactories()) {
		output_ << DescribeFactory(*factory) << '\n';
	}
}

void GameRenderer::SwitchViewMode() {
	cell_highlighter_.SwitchMode();
}

void GameRenderer::ShowMessage(const std::string& message) const {
	output_ << message << '\n';
}

void GameRenderer::ShowMoveResult(RobotMover::MoveResult moveResult) const {
	ShowResultMessage(kMoveResultMessages, moveResult);
}

void GameRenderer::ShowAbilityResult(AbilityExecutor::Result result) const {
	ShowResultMessage(kAbilityResultMessages, result);
}

template <typename Result>
void GameRenderer::ShowResultMessage(const std::map<Result, std::string>& messages,
	Result result) const {
	const auto messageIterator = messages.find(result);
	ShowMessage(messageIterator != messages.end() ? messageIterator->second : "Unknown result.");
}

void GameRenderer::ShowMenu(const std::string& title,
	const std::vector<std::string>& options) const {
	ShowMessage(title);
	for (std::size_t index = 0; index < options.size(); ++index) {
		ShowMessage(std::to_string(index + 1) + ". " + options[index]);
	}
}

void GameRenderer::ShowTargets(const std::vector<Position>& targets) const {
	std::string description = "Valid targets (row, column):";
	for (const Position& target : targets) {
		description += " " + DescribePosition(target);
	}
	ShowMessage(description);
}

void GameRenderer::ShowAbilityUse(const Robot& user, const Ability& ability,
	const std::optional<Position>& target, AbilityExecutor::Result result) const {
	if (result == AbilityExecutor::Result::kUsed) {
		const std::string targetText = target.has_value() ? " at " + DescribePosition(*target) : "";
		ShowMessage(user.GetName() + " used " + ability.GetName() + targetText + ".");
	}
	else if (result == AbilityExecutor::Result::kBlockedByOverload) {
		ShowMessage(user.GetName() + ": " + ability.GetName() + " was blocked by Overload.");
	}
}

void GameRenderer::ShowRobotMove(const Robot& robot, const Position& newPosition) const {
	ShowMessage(robot.GetName() + " moved to " + DescribePosition(newPosition) + ".");
}

void GameRenderer::ShowRobotInteraction(const Robot& actor, const Robot& target,
	int targetHealthBefore) const {
	const bool isAttack = actor.IsEnemyOf(target);
	std::string message = actor.GetName() + (isAttack ? " attacked " : " healed ") + target.GetName()
		+ ": HP " + std::to_string(targetHealthBefore) + " -> " + std::to_string(target.GetHealth());
	if (isAttack && target.GetHealth() == targetHealthBefore) {
		message += " (blocked by a shield)";
	}
	if (!target.IsAlive()) {
		message += " (destroyed)";
	}
	ShowMessage(message + ".");
}

void GameRenderer::ShowRobotStatuses(const Robot& robot) const {
	const std::vector<std::string> statuses = robot.GetStatuses().Describe();
	ShowMessage(robot.GetName() + " statuses: " + (statuses.empty() ? "none" : JoinTexts(statuses)) + ".");
}

void GameRenderer::ShowStatusDamage(const Robot& robot, int damage, int healthBefore) const {
	const int lostHealth = healthBefore - robot.GetHealth();
	std::string message = robot.GetName() + " takes " + std::to_string(damage)
		+ " damage from statuses: HP " + std::to_string(healthBefore) + " -> "
		+ std::to_string(robot.GetHealth());
	if (lostHealth < damage) {
		message += " (a shield absorbed " + std::to_string(damage - lostHealth) + ")";
	}
	ShowMessage(message + ".");
}

char GameRenderer::GetCellSymbol(const Position& position) const {
	if (!field_.IsPassable(position)) {
		return field_.IsFactoryAt(position) ? 'F' : '#';
	}
	const Robot* occupant = field_.GetRobotAt(position);
	if (occupant != nullptr) {
		return GetRobotSymbol(*occupant);
	}
	const int movementCost = field_.GetMovementCost(position);
	return (movementCost == Cell::kMinimumMovementCost)
		? '.'
		: static_cast<char>('0' + movementCost);
}

char GameRenderer::GetStatusMarker(const Position& position) const {
	return field_.HasCellStatuses(position) ? '*' : ' ';
}

char GameRenderer::GetRobotSymbol(const Robot& robot) const {
	if (&robot == &player_robot_) {
		return 'P';
	}
	return robot.IsEnemyOf(player_robot_) ? 'E' : 'A';
}

std::string GameRenderer::DescribeRobot(const Robot& robot) const {
	std::ostringstream description;
	description << style_.Symbol(static_cast<int>(cell_highlighter_.GetMode()), GetRobotSymbol(robot)) << " "
		<< robot.GetName()
		<< " [rank " << robot.GetRank()
		<< ", HP " << robot.GetHealth() << "/" << robot.GetMaximumHealth()
		<< ", ATK " << robot.GetAttackPower()
		<< ", EN " << robot.GetEnergy() << "/" << robot.GetMaximumEnergy()
		<< ", SPD " << robot.GetSpeed()
		<< ", EXP " << robot.GetExperience() << "/" << robot.GetExperienceForRankUp()
		<< DescribeList("abilities", robot.GetAbilities().Describe())
		<< DescribeList("statuses", robot.GetStatuses().Describe())
		<< "]";
	return description.str();
}

std::string GameRenderer::DescribeList(const std::string& label,
	const std::vector<std::string>& items) const {
	if (items.empty()) {
		return "";
	}
	return ", " + label + ": " + JoinTexts(items);
}

std::string GameRenderer::JoinTexts(const std::vector<std::string>& texts) const {
	std::string joinedText;
	for (std::size_t index = 0; index < texts.size(); ++index) {
		joinedText += (index == 0 ? "" : "; ") + texts[index];
	}
	return joinedText;
}

std::string GameRenderer::DescribePosition(const Position& position) const {
	return "(" + std::to_string(position.GetRow()) + ", " + std::to_string(position.GetColumn()) + ")";
}

std::string GameRenderer::DescribeFactory(const RobotFactory& factory) const {
	const int turnsUntilProduction = factory.GetTurnsUntilNextProduction();
	if (turnsUntilProduction == 0) {
		return std::string(1, style_.Symbol(static_cast<int>(cell_highlighter_.GetMode()), 'F'))
			+ " Factory: ready, waiting for free space";
	}
	return std::string(1, style_.Symbol(static_cast<int>(cell_highlighter_.GetMode()), 'F'))
		+ " Factory: next robot in " + std::to_string(turnsUntilProduction) + " turns";
}
