#include "computer_controller.h"

#include <algorithm>
#include <optional>
#include <utility>

#include "ability.h"
#include "game_renderer.h"
#include "robot.h"

ComputerController::ComputerController(Robot& robot, GameField& field, RobotMover& mover,
	const AbilityExecutor& abilityExecutor, GameRenderer& renderer, Robot::Faction playerFaction)
	: robot_(robot),
	field_(field),
	mover_(mover),
	ability_executor_(abilityExecutor),
	renderer_(renderer),
	path_finder_(field, mover),
	player_faction_(playerFaction) {
}

void ComputerController::PlayTurn() {
	if (!robot_.IsAlive()) {
		return;
	}
	const std::vector<std::string> statusesBefore = robot_.GetStatuses().Describe();
	Act();
	if (robot_.GetStatuses().Describe() != statusesBefore) {
		renderer_.ShowRobotStatuses(robot_);
	}
}

void ComputerController::Act() {
	const Robot* target = ChooseTarget();
	if (target == nullptr) {
		return;
	}
	UseAbilities(*target);
	target = ChooseTarget();
	if (target != nullptr) {
		MoveTowards(*target);
	}
}

bool ComputerController::IsControlling(const Robot& robot) const {
	return &robot_ == &robot;
}

std::vector<Robot*> ComputerController::FindTargetCandidates() const {
	std::vector<Robot*> woundedAllies;
	if (robot_.GetFaction() == player_faction_) {
		woundedAllies = FindRobotsByDistance(
			[this](const Robot& other) { return IsWoundedAlly(other); });
	}
	const std::vector<Robot*> enemies = FindRobotsByDistance(
		[this](const Robot& other) { return IsEnemy(other); });
	const std::vector<const std::vector<Robot*>*> groups = { &woundedAllies, &enemies };
	std::vector<Robot*> candidates;
	for (const bool isAdjacent : { true, false }) {
		for (const std::vector<Robot*>* group : groups) {
			for (Robot* robot : *group) {
				if (IsAdjacent(*robot) == isAdjacent) {
					candidates.push_back(robot);
				}
			}
		}
	}
	return candidates;
}

bool ComputerController::IsAdjacent(const Robot& other) const {
	const std::optional<Position> ownPosition = field_.FindRobotPosition(robot_);
	const std::optional<Position> otherPosition = field_.FindRobotPosition(other);
	return ownPosition.has_value() && otherPosition.has_value()
		&& ownPosition->DistanceTo(*otherPosition) == 1;
}

std::vector<Robot*> ComputerController::FindRobotsByDistance(
	const std::function<bool(const Robot&)>& isSuitable) const {
	std::vector<Robot*> robots;
	const std::optional<Position> ownPosition = field_.FindRobotPosition(robot_);
	if (!ownPosition.has_value()) {
		return robots;
	}
	std::vector<std::pair<int, Robot*>> robotsWithDistance;
	for (Robot* candidate : field_.GetRobots()) {
		const std::optional<Position> candidatePosition = field_.FindRobotPosition(*candidate);
		if (isSuitable(*candidate) && candidatePosition.has_value()) {
			robotsWithDistance.emplace_back(ownPosition->DistanceTo(*candidatePosition), candidate);
		}
	}
	std::stable_sort(robotsWithDistance.begin(), robotsWithDistance.end(),
		[](const std::pair<int, Robot*>& first, const std::pair<int, Robot*>& second) {
			return first.first < second.first;
		});
	for (const std::pair<int, Robot*>& robotWithDistance : robotsWithDistance) {
		robots.push_back(robotWithDistance.second);
	}
	return robots;
}

Robot* ComputerController::ChooseTarget() const {
	const std::vector<Robot*> candidates = FindTargetCandidates();
	for (Robot* candidate : candidates) {
		if (FindPathTo(*candidate).has_value()) {
			return candidate;
		}
	}
	return candidates.empty() ? nullptr : candidates.front();
}

std::optional<std::vector<RobotMover::Direction>> ComputerController::FindPathTo(
	const Robot& target) const {  
	const std::optional<Position> ownPosition = field_.FindRobotPosition(robot_);
	const std::optional<Position> targetPosition = field_.FindRobotPosition(target);
	if (!ownPosition.has_value() || !targetPosition.has_value()) {
		return std::nullopt;
	}
	std::optional<std::vector<RobotMover::Direction>> path =
		path_finder_.FindPath(*ownPosition, *targetPosition);
	if (!path.has_value() || path->empty()) {
		return std::nullopt;
	}
	return path;
}

bool ComputerController::IsWoundedAlly(const Robot& other) const {
	return &other != &robot_ && !robot_.IsEnemyOf(other)
		&& other.GetHealth() < other.GetMaximumHealth();
}

bool ComputerController::IsEnemy(const Robot& other) const {
	return robot_.IsEnemyOf(other);
}

void ComputerController::UseAbilities(const Robot& target) {
	const std::optional<Position> approachPosition = field_.FindRobotPosition(target);
	if (!approachPosition.has_value()) {
		return;
	}
	for (Ability* ability : robot_.GetAbilities().GetAll()) {
		while (UseAbilityOnce(*ability, *approachPosition)) {
		}
	}
}

bool ComputerController::UseAbilityOnce(Ability& ability, const Position& approachPosition) {
	std::vector<std::optional<Position>> candidateTargets;
	if (ability.RequiresTarget()) {
		for (const Position& position : ability.GetValidTargets(robot_, field_)) {
			candidateTargets.emplace_back(position);
		}
	}
	else {
		candidateTargets.emplace_back(std::nullopt);
	}
	const std::optional<Position>* bestTarget = nullptr;
	int bestBenefit = 0;
	for (const std::optional<Position>& candidateTarget : candidateTargets) {
		const int benefit = ability.EvaluateUse(robot_, field_, candidateTarget, approachPosition);
		if (benefit > bestBenefit) {
			bestBenefit = benefit;
			bestTarget = &candidateTarget;
		}
	}
	if (bestTarget == nullptr) {
		return false;
	}
	const AbilityExecutor::Result result = ability_executor_.UseAbility(robot_, ability, *bestTarget);
	renderer_.ShowAbilityUse(robot_, ability, *bestTarget, result);
	return result == AbilityExecutor::Result::kUsed
		|| result == AbilityExecutor::Result::kBlockedByOverload;
}

void ComputerController::MoveTowards(const Robot& target) {
	const std::optional<std::vector<RobotMover::Direction>> path = FindPathTo(target);
	if (!path.has_value()) {
		return;
	}
	const RobotMover::Direction direction = path->front();
	const int cellCount = CountLeadingSteps(*path);
	Robot* neighbor = FindRobotAhead(direction, cellCount);
	const int neighborHealthBefore = (neighbor != nullptr) ? neighbor->GetHealth() : 0;
	const std::optional<Position> positionBefore = field_.FindRobotPosition(robot_);

	const RobotMover::MoveResult result = mover_.MoveRobot(robot_, direction, cellCount);

	const std::optional<Position> positionAfter = field_.FindRobotPosition(robot_);
	if (positionBefore.has_value() && positionAfter.has_value() && !(*positionBefore == *positionAfter)) {
		renderer_.ShowRobotMove(robot_, *positionAfter);
	}
	if (result == RobotMover::MoveResult::kInteracted && neighbor != nullptr) {
		renderer_.ShowRobotInteraction(robot_, *neighbor, neighborHealthBefore);
	}
}

Robot* ComputerController::FindRobotAhead(RobotMover::Direction direction, int cellCount) const {
	std::optional<Position> position = field_.FindRobotPosition(robot_);
	for (int step = 0; step < cellCount && position.has_value(); ++step) {
		position = mover_.GetTargetPosition(*position, direction);
		Robot* robot = position.has_value() ? field_.GetRobotAt(*position) : nullptr;
		if (robot != nullptr) {
			return robot;
		}
	}
	return nullptr;
}

int ComputerController::CountLeadingSteps(const std::vector<RobotMover::Direction>& path) const {
	const auto firstDifferentStep = std::find_if(path.begin(), path.end(),
		[&path](RobotMover::Direction step) { return step != path.front(); });
	return static_cast<int>(firstDifferentStep - path.begin());
}