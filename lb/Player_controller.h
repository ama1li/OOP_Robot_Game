#ifndef PLAYER_CONTROLLER_H_
#define PLAYER_CONTROLLER_H_

#include <functional>
#include <map>

#include "console_input_reader.h"
#include "robot_mover.h"

class GameRenderer;
class PlayerAbilityDialog;
class Robot;

class PlayerController {
public:
	PlayerController(Robot& robot, RobotMover& mover, ConsoleInputReader& inputReader,
		GameRenderer& renderer, PlayerAbilityDialog& abilityDialog);

	PlayerController(const PlayerController&) = delete;
	PlayerController& operator=(const PlayerController&) = delete;

	void ChooseStartingAbility();
	void PlayTurn(const std::function<bool()>& isGameFinished);
	bool IsExitRequested() const;

private:
	using CommandHandler = std::function<bool()>;

	bool Move(RobotMover::Direction direction);
	bool UseAbility();
	bool SwitchView();
	bool RequestExit();
	bool IsActionPerformed(RobotMover::MoveResult moveResult) const;

	Robot& robot_;
	RobotMover& mover_;
	ConsoleInputReader& input_reader_;
	GameRenderer& renderer_;
	PlayerAbilityDialog& ability_dialog_;
	bool is_exit_requested_;
	std::map<ConsoleInputReader::Command, CommandHandler> command_handlers_;
};

#endif