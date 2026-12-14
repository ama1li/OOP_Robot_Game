#include "game_level.h"

#include <array>
#include <sstream>
#include <algorithm>
#include <utility>
#include <vector>

#include "cell_status_generator.h"
#include "level_validator.h"

GameLevel::GameLevel(RandomSource randomSource, int difficulty, const std::optional<std::string>& layout, Robot* previousPlayer)
	: random_source_(randomSource),
	field_(kRows, kColumns, random_source_),
	player_robot_("Me", Robot::Faction::kRed, 120, 20, 50, 4, 30),
	ally_robot_("Friend", Robot::Faction::kRed, 80, 10, 40, 4, 30),
	first_enemy_("1", Robot::Faction::kBlue, 80, 15, 40, 3, 30),
	second_enemy_("2", Robot::Faction::kBlue, 60, 12, 30, 4, 30),
	third_enemy_("3", Robot::Faction::kBlue, 60, 12, 30, 4, 30),
	enemy_factory_(kFactorySpawn, 8, Robot::Faction::kBlue, ability_factory_, random_source_),
	is_loaded_(false) {
	if (previousPlayer != nullptr) {
		player_robot_.TransferProgressFrom(*previousPlayer);
		player_robot_.PrepareNextLevel();
	}
	for (Robot* enemy : { &first_enemy_, &second_enemy_, &third_enemy_ }) {
		for (int rank = 1; rank < difficulty && rank < 30; ++rank) {
			enemy->GainExperience(enemy->GetExperienceForRankUp());
		}
	}
	is_loaded_ = ConfigureTerrain(layout, difficulty) && PlaceRobots() && PlaceEnemyFactory()
		&& GiveAbilitiesToEnemies();
	if (is_loaded_) {
		if (!layout.has_value()) {
			GenerateCellStatuses(difficulty);
		}
	}
}

bool GameLevel::IsLoaded() const {
	return is_loaded_;
}

GameField& GameLevel::GetField() {
	return field_;
}

Robot& GameLevel::GetPlayerRobot() {
	return player_robot_;
}

bool GameLevel::ConfigureTerrain(const std::optional<std::string>& layout, int difficulty) {
	if (layout.has_value()) {
		if (!LevelValidator().IsValid(*layout)) {
			return false;
		}
		for (int row = 0; row < kRows; ++row) {
			for (int column = 0; column < kColumns; ++column) {
				const Position position(row, column);
				const char symbol = (*layout)[row * kColumns + column];
				if (symbol == '#') {
					field_.SetPassable(position, false);
				}
				else if (symbol >= '1' && symbol <= '9') {
					field_.SetMovementCost(position, symbol - '0');
				}
				else if (symbol == '*') {
					field_.AddCellStatus(position, StatusFactory::Kind::kBurning);
				}
				else if (symbol != '.') {
					return false;
				}
			}
		}
		return true;
	}
	// Keep spawn cells and paths to the initial enemies open.
	std::string terrain(kLayoutSize, '.');
	for (int row = 1; row < kRows - 1; ++row) {
		for (int column = 1; column < kColumns - 1; ++column) {
			const int index = row * kColumns + column;
			if (random_source_.NextInt(1, 100) <= 8 + std::min(difficulty, 12)) {
				terrain[index] = '#';
				if (!LevelValidator().IsValid(terrain)) {
					terrain[index] = '.';
				}
			}
		}
	}
	for (int row = 1; row < kRows - 1; ++row) {
		for (int column = 1; column < kColumns - 1; ++column) {
			const Position position(row, column);
			if (terrain[row * kColumns + column] == '#') {
				field_.SetPassable(position, false);
			}
			else if (random_source_.NextInt(1, 100) <= 25) {
				field_.SetMovementCost(position, random_source_.NextInt(2, 4));
			}
		}
	}
	return true;
}

bool GameLevel::PlaceRobots() {
	return field_.PlaceRobot(player_robot_, kPlayerSpawn)
		&& field_.PlaceRobot(ally_robot_, kAllySpawn)
		&& field_.PlaceRobot(third_enemy_, kEnemySpawns[2])
		&& field_.PlaceRobot(second_enemy_, kEnemySpawns[1])
		&& field_.PlaceRobot(first_enemy_, kEnemySpawns[0]);
}

bool GameLevel::PlaceEnemyFactory() {
	return field_.PlaceFactory(enemy_factory_);
}

bool GameLevel::GiveAbilitiesToEnemies() {
	const std::array<Robot*, 3> enemies = { &first_enemy_, &second_enemy_, &third_enemy_ };
	for (Robot* enemy : enemies) {
		if (!enemy->GetAbilities().Learn(ability_factory_.CreateRandomEnemyAbility(random_source_))) {
			return false;
		}
	}
	return true;
}

void GameLevel::GenerateCellStatuses(int difficulty) {
	CellStatusGenerator cellStatusGenerator(random_source_);
	cellStatusGenerator.Generate(field_, difficulty);
}
