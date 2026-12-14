#include "player_ability_dialog.h"

#include "ability.h"
#include "game_renderer.h"
#include "robot.h"

PlayerAbilityDialog::PlayerAbilityDialog(const GameField& field, ConsoleInputReader& inputReader,
	GameRenderer& renderer, const AbilityFactory& abilityFactory,
	const AbilityExecutor& abilityExecutor)
	: field_(field),
	input_reader_(inputReader),
	renderer_(renderer),
	ability_factory_(abilityFactory),
	ability_executor_(abilityExecutor) {
}

void PlayerAbilityDialog::ChooseStartingAbility(Robot& player) {
	const std::vector<AbilityFactory::Kind> kinds = ability_factory_.GetAllKinds();
	std::vector<std::string> descriptions;
	for (const AbilityFactory::Kind kind : kinds) {
		descriptions.push_back(ability_factory_.Create(kind)->Describe());
	}
	const std::optional<std::size_t> choice =
		AskOption("Choose your starting ability:", descriptions, false);
	if (choice.has_value()) {
		player.GetAbilities().Learn(ability_factory_.Create(kinds[*choice]));
	}
}

void PlayerAbilityDialog::SpendAbilityPoints(Robot& player) {
	while (player.GetUnspentAbilityPoints() > 0) {
		const std::vector<RewardOption> options = BuildRewardOptions(player);
		if (options.empty()) {
			return;
		}
		std::vector<std::string> descriptions;
		for (const RewardOption& option : options) {
			descriptions.push_back(option.first);
		}
		const std::optional<std::size_t> choice =
			AskOption("Your robot ranked up! Choose a reward:", descriptions, false);
		if (!choice.has_value() || !options[*choice].second()) {
			return;
		}
		player.SpendAbilityPoint();
	}
}

void PlayerAbilityDialog::UseAbility(Robot& player) {
	const std::vector<Ability*> abilities = player.GetAbilities().GetAll();
	if (abilities.empty()) {
		renderer_.ShowMessage("You have no abilities.");
		return;
	}
	std::vector<std::string> descriptions;
	for (const Ability* ability : abilities) {
		descriptions.push_back(ability->Describe());
	}
	const std::optional<std::size_t> choice = AskOption("Choose an ability:", descriptions, true);
	if (!choice.has_value()) {
		return;
	}
	Ability& ability = *abilities[*choice];
	std::optional<Position> target;
	if (ability.RequiresTarget()) {
		target = ChooseTarget(player, ability);
		if (!target.has_value()) {
			return;
		}
	}
	renderer_.ShowAbilityResult(ability_executor_.UseAbility(player, ability, target));
}

std::optional<std::size_t> PlayerAbilityDialog::AskOption(const std::string& title,
	const std::vector<std::string>& options, bool canCancel) {
	renderer_.ShowMenu(title, options);
	const int minimumNumber = canCancel ? 0 : 1;
	const std::string prompt = canCancel ? "Choice (0 - cancel): " : "Choice: ";
	const std::optional<int> number = input_reader_.ReadNumber(prompt, minimumNumber,
		static_cast<int>(options.size()));
	if (!number.has_value()) {
		return canCancel ? std::nullopt : std::optional<std::size_t>(0);
	}
	if (*number == 0) {
		return std::nullopt;
	}
	return static_cast<std::size_t>(*number - 1);
}

std::vector<PlayerAbilityDialog::RewardOption> PlayerAbilityDialog::BuildRewardOptions(
	Robot& player) const {
	std::vector<RewardOption> options;
	for (const AbilityFactory::Kind kind : ability_factory_.GetAllKinds()) {
		const std::unique_ptr<Ability> newAbility = ability_factory_.Create(kind);
		if (!player.GetAbilities().Contains(*newAbility)) {
			options.emplace_back("Learn: " + newAbility->Describe(), [this, &player, kind] {
				return player.GetAbilities().Learn(ability_factory_.Create(kind));
				});
		}
	}
	for (Ability* ability : player.GetAbilities().GetAll()) {
		if (ability->CanUpgrade()) {
			options.emplace_back("Upgrade " + ability->GetName() + ": " + ability->DescribeUpgrade(),
				[ability] { return ability->Upgrade(); });
		}
	}
	return options;
}

std::optional<Position> PlayerAbilityDialog::ChooseTarget(const Robot& player,
	const Ability& ability) {
	const std::vector<Position> targets = ability.GetValidTargets(player, field_);
	if (targets.empty()) {
		renderer_.ShowMessage("There are no valid targets.");
		return std::nullopt;
	}
	renderer_.ShowTargets(targets);
	return input_reader_.ReadPosition("Target (row column, empty line - cancel): ");
}
