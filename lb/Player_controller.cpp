#include "player_controller.h"

#include "game_renderer.h"
#include "player_ability_dialog.h"
#include "robot.h"

PlayerController::PlayerController(Robot& robot, RobotMover& mover,
	ConsoleInputReader& inputReader, GameRenderer& renderer, PlayerAbilityDialog& abilityDialog)
	: robot_(robot),
	mover_(mover),
	input_reader_(inputReader),
	renderer_(renderer),
	ability_dialog_(abilityDialog),
	is_exit_requested_(false) {
	using Command = ConsoleInputReader::Command;
	using Direction = RobotMover::Direction;
	// To add a command, register its handler here.
	command_handlers_ = {
		{ Command::kMoveUp, [this] { return Move(Direction::kUp); } },
		{ Command::kMoveDown, [this] { return Move(Direction::kDown); } },
		{ Command::kMoveLeft, [this] { return Move(Direction::kLeft); } },
		{ Command::kMoveRight, [this] { return Move(Direction::kRight); } },
		{ Command::kUseAbility, [this] { return UseAbility(); } },
		{ Command::kSwitchView, [this] { return SwitchView(); } },
		{ Command::kEndTurn, [] { return true; } },
		{ Command::kExit, [this] { return RequestExit(); } }
	};
}

void PlayerController::ChooseStartingAbility() {
	ability_dialog_.ChooseStartingAbility(robot_);
}

void PlayerController::PlayTurn(const std::function<bool()>& isGameFinished) {
	while (true) {
		// A rank may be gained by using an ability, so the reward is offered before every command.
		ability_dialog_.SpendAbilityPoints(robot_);
		renderer_.RenderField();
		const ConsoleInputReader::Command command = input_reader_.ReadCommand();
		const auto handlerIterator = command_handlers_.find(command);
		if (handlerIterator == command_handlers_.end()) {
			renderer_.ShowMessage("Command is not supported.");
			continue;
		}
		if (handlerIterator->second() || isGameFinished()) {
			return;
		}
	}
}

bool PlayerController::IsExitRequested() const {
	return is_exit_requested_;
}

bool PlayerController::Move(RobotMover::Direction direction) {
	const RobotMover::MoveResult moveResult = mover_.MoveRobot(robot_, direction);
	renderer_.ShowMoveResult(moveResult);
	return IsActionPerformed(moveResult);
}

bool PlayerController::UseAbility() {
	ability_dialog_.UseAbility(robot_);
	return false;
}

bool PlayerController::SwitchView() {
	renderer_.SwitchViewMode();
	return false;
}

bool PlayerController::RequestExit() {
	is_exit_requested_ = true;
	return true;
}

bool PlayerController::IsActionPerformed(RobotMover::MoveResult moveResult) const {
	return moveResult == RobotMover::MoveResult::kMoved
		|| moveResult == RobotMover::MoveResult::kInteracted;
}