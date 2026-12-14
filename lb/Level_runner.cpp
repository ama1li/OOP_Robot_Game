#include "level_runner.h"
#include "game_renderer.h"
#include "player_ability_dialog.h"
#include "player_controller.h"

GameSession::State LevelRunner::Run(GameLevel& level, const VisualStyle& style, int number, int count) {
	output_ << "Level " << number;
	if (count > 0) {
		output_ << "/" << count;
	}
	output_ << '\n';
	if (!level.IsLoaded()) {
		return GameSession::State::kError;
	}
	AbilityFactory factory;
	RobotMover mover(level.GetField());
	AbilityExecutor executor(level.GetField());
	GameRenderer renderer(level.GetField(), level.GetPlayerRobot(), output_, style);
	renderer.SetFrameHook([&] {
		if (frame_) {
			frame_();
		}
		output_ << "Level " << number;
		if (count > 0) {
			output_ << "/" << count;
		}
		output_ << '\n';
		});
	PlayerAbilityDialog dialog(level.GetField(), input_, renderer, factory, executor);
	PlayerController controller(level.GetPlayerRobot(), mover, input_, renderer, dialog);
	GameSession session(level.GetField(), mover, executor, level.GetPlayerRobot(), controller, renderer);
	return session.Run();
}
