#include "game_session.h"

#include <algorithm>

#include "game_renderer.h"
#include "player_controller.h"
#include "robot.h"
#include "robot_factory.h"
#include "robot_mover.h"

const std::map<GameSession::State, std::string> GameSession::kStateDescriptions = {
	{ State::kInProgress, "The game is in progress." },
	{ State::kVictory, "Victory! All enemy robots are destroyed." },
	{ State::kDefeat, "Defeat! Your robot was destroyed." },
	{ State::kExited, "You left the game." },
	{ State::kError, "Error: the player robot is not placed on the field." }
};

GameSession::GameSession(GameField& field, RobotMover& mover, const AbilityExecutor& abilityExecutor,
	Robot& playerRobot, PlayerController& playerController, GameRenderer& renderer)
	: field_(field),
	mover_(mover),
	ability_executor_(abilityExecutor),
	player_robot_(playerRobot),
	player_controller_(playerController),
	renderer_(renderer),
	turn_number_(0),
	state_(State::kInProgress) {
	UpdateState();
}

GameSession::State GameSession::Run() {
	if (!field_.IsRobotPlaced(player_robot_)) {
		state_ = State::kError;
	}
	if (state_ == State::kInProgress && player_robot_.GetAbilities().GetAll().empty()) {
		player_controller_.ChooseStartingAbility();
	}
	while (state_ == State::kInProgress) {
		PlayTurn();
	}
	renderer_.RenderField();
	renderer_.ShowMessage(DescribeState());
	return state_;
}

void GameSession::PlayTurn() {
	++turn_number_;
	renderer_.ShowMessage("=== Turn " + std::to_string(turn_number_) + " ===");
	player_controller_.PlayTurn([this] {
		UpdateState();
		return state_ != State::kInProgress;
		});
	if (player_controller_.IsExitRequested()) {
		state_ = State::kExited;
		return;
	}
	UpdateState();
	if (state_ != State::kInProgress) {
		return;
	}
	PlayComputerTurns();
	FinishTurnForAllRobots();
	RunFactories();
	UpdateState();
}

void GameSession::PlayComputerTurns() {
	AddMissingComputerControllers();
	for (ComputerController& computerController : computer_controllers_) {
		if (!player_robot_.IsAlive()) {
			return;
		}
		computerController.PlayTurn();
	}
}

void GameSession::AddMissingComputerControllers() {
	for (Robot* robot : field_.GetRobots()) {
		if (robot != &player_robot_ && !HasComputerController(*robot)) {
			computer_controllers_.emplace_back(*robot, field_, mover_, ability_executor_, renderer_,
				player_robot_.GetFaction());
		}
	}
}

bool GameSession::HasComputerController(const Robot& robot) const {
	return std::any_of(computer_controllers_.begin(), computer_controllers_.end(),
		[&robot](const ComputerController& controller) {
			return controller.IsControlling(robot);
		});
}

void GameSession::FinishTurnForAllRobots() {
	for (Robot* robot : field_.GetRobots()) {
		robot->RestoreEnergy(robot->GetMaximumEnergy() * kEnergyRestorePercent / 100);
		const int healthBefore = robot->GetHealth();
		const int statusDamage = robot->ProcessStatusesAtTurnEnd();
		if (statusDamage > 0) {
			renderer_.ShowStatusDamage(*robot, statusDamage, healthBefore);
		}
	}
	field_.RemoveDeadRobots();
}

void GameSession::RunFactories() {
	for (RobotFactory* factory : field_.GetFactories()) {
		const Robot* producedRobot = factory->TryProduceRobot(field_);
		if (producedRobot != nullptr) {
			renderer_.ShowMessage("The factory produced a new robot: " + producedRobot->GetName() + ".");
		}
	}
}

void GameSession::UpdateState() {
	field_.RemoveDeadRobots();
	if (!player_robot_.IsAlive()) {
		state_ = State::kDefeat;
	}
	else if (!HasLivingEnemies()) {
		state_ = State::kVictory;
	}
	else {
		state_ = State::kInProgress;
	}
}

bool GameSession::HasLivingEnemies() const {
	for (const Robot* robot : field_.GetRobots()) {
		if (robot->IsEnemyOf(player_robot_)) {
			return true;
		}
	}
	return false;
}

std::string GameSession::DescribeState() const {
	const auto descriptionIterator = kStateDescriptions.find(state_);
	if (descriptionIterator == kStateDescriptions.end()) {
		return "Unknown game status.";
	}
	return descriptionIterator->second;
}
