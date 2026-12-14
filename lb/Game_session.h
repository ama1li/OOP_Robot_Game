#ifndef GAME_SESSION_H_
#define GAME_SESSION_H_

#include <map>
#include <string>
#include <vector>

#include "computer_controller.h"
#include "game_field.h"

class GameRenderer;
class PlayerController;

class GameSession {
public:
	enum class State {
		kInProgress,
		kVictory,
		kDefeat,
		kExited,
		kError  // the player robot is not placed on the field
	};

	GameSession(GameField& field, RobotMover& mover, const AbilityExecutor& abilityExecutor,
		Robot& playerRobot, PlayerController& playerController, GameRenderer& renderer);

	State Run();

private:
	static constexpr int kEnergyRestorePercent = 20;

	// To add a state, add an enum value and one line to this table.
	static const std::map<State, std::string> kStateDescriptions;

	void PlayTurn();
	void PlayComputerTurns();
	void AddMissingComputerControllers();
	bool HasComputerController(const Robot& robot) const;
	void FinishTurnForAllRobots();
	void RunFactories();
	void UpdateState();
	bool HasLivingEnemies() const;
	std::string DescribeState() const;

	GameField& field_;
	RobotMover& mover_;
	const AbilityExecutor& ability_executor_;
	Robot& player_robot_;
	PlayerController& player_controller_;
	GameRenderer& renderer_;
	std::vector<ComputerController> computer_controllers_;
	int turn_number_;
	State state_;
};

#endif