#ifndef GAME_LEVEL_H_
#define GAME_LEVEL_H_

#include <optional>
#include <string>
#include <array>

#include "ability_factory.h"
#include "game_field.h"
#include "random_source.h"
#include "robot.h"
#include "robot_factory.h"

// Owns the demonstration scene: the game field, all initial robots and the enemy factory.
class GameLevel {
public:
	static constexpr int kRows = 8;
	static constexpr int kColumns = 12;
	static constexpr int kLayoutSize = kRows * kColumns;
	static constexpr const char* kLayoutSymbols = ".#*123456789";
	inline static const Position kPlayerSpawn{ 0, 0 };
	inline static const Position kAllySpawn{ 1, 0 };
	inline static const Position kFactorySpawn{ 6, 0 };
	inline static const std::array<Position, 3> kEnemySpawns = {
		Position(3, 10), Position(6, 9), Position(7, 11)
	};
	GameLevel(RandomSource randomSource, int difficulty, const std::optional<std::string>& layout, Robot* previousPlayer);

	// The field keeps pointers to the robots and the factory owned by this object,
	// so the level must stay at one place in memory.
	GameLevel(const GameLevel&) = delete;
	GameLevel& operator=(const GameLevel&) = delete;

	// False if the terrain or the objects could not be set up on the field.
	bool IsLoaded() const;

	GameField& GetField();
	Robot& GetPlayerRobot();

private:
	bool ConfigureTerrain(const std::optional<std::string>& layout, int difficulty);
	bool PlaceRobots();
	bool PlaceEnemyFactory();
	bool GiveAbilitiesToEnemies();
	void GenerateCellStatuses(int difficulty);

	RandomSource random_source_;
	AbilityFactory ability_factory_;
	GameField field_;
	Robot player_robot_;
	Robot ally_robot_;
	Robot first_enemy_;
	Robot second_enemy_;
	Robot third_enemy_;
	RobotFactory enemy_factory_;
	bool is_loaded_;
};

#endif
