#ifndef PLAYER_ABILITY_DIALOG_H_
#define PLAYER_ABILITY_DIALOG_H_

#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "ability_executor.h"
#include "ability_factory.h"
#include "console_input_reader.h"
#include "game_field.h"

class Ability;
class GameRenderer;
class Robot;
class PlayerAbilityDialog {
public:
	PlayerAbilityDialog(const GameField& field, ConsoleInputReader& inputReader,
		GameRenderer& renderer, const AbilityFactory& abilityFactory,
		const AbilityExecutor& abilityExecutor);

	void ChooseStartingAbility(Robot& player);
	void SpendAbilityPoints(Robot& player);
	void UseAbility(Robot& player);

private:
	using RewardOption = std::pair<std::string, std::function<bool()>>;
	std::optional<std::size_t> AskOption(const std::string& title,
		const std::vector<std::string>& options, bool canCancel);
	std::vector<RewardOption> BuildRewardOptions(Robot& player) const;
	std::optional<Position> ChooseTarget(const Robot& player, const Ability& ability);

	const GameField& field_;
	ConsoleInputReader& input_reader_;
	GameRenderer& renderer_;
	const AbilityFactory& ability_factory_;
	const AbilityExecutor& ability_executor_;
};

#endif