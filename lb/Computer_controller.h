#ifndef COMPUTER_CONTROLLER_H_
#define COMPUTER_CONTROLLER_H_

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "ability_executor.h"
#include "game_field.h"
#include "path_finder.h"
#include "robot.h"
#include "robot_mover.h"

class Ability;
class GameRenderer;

class ComputerController {
public:
	ComputerController(Robot& robot, GameField& field, RobotMover& mover,
		const AbilityExecutor& abilityExecutor, GameRenderer& renderer,
		Robot::Faction playerFaction);

	void PlayTurn();
	bool IsControlling(const Robot& robot) const;

private:
	void Act();
	std::vector<Robot*> FindTargetCandidates() const;
	bool IsAdjacent(const Robot& other) const;
	std::vector<Robot*> FindRobotsByDistance(
		const std::function<bool(const Robot&)>& isSuitable) const;
	Robot* ChooseTarget() const;
	std::optional<std::vector<RobotMover::Direction>> FindPathTo(const Robot& target) const;
	bool IsWoundedAlly(const Robot& other) const;
	bool IsEnemy(const Robot& other) const;
	void UseAbilities(const Robot& target);
	bool UseAbilityOnce(Ability& ability, const Position& approachPosition);
	void MoveTowards(const Robot& target);
	Robot* FindRobotAhead(RobotMover::Direction direction, int cellCount) const;
	int CountLeadingSteps(const std::vector<RobotMover::Direction>& path) const;

	Robot& robot_;
	GameField& field_;
	RobotMover& mover_;
	const AbilityExecutor& ability_executor_;
	GameRenderer& renderer_;
	PathFinder path_finder_;
	Robot::Faction player_faction_;
};

#endif