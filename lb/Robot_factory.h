#ifndef ROBOT_FACTORY_H_
#define ROBOT_FACTORY_H_

#include <memory>
#include <optional>
#include <vector>

#include "position.h"
#include "robot.h"

class AbilityFactory;
class GameField;
class RandomSource;

class RobotFactory {
public:
	static constexpr int kSideLength = 2;
	static constexpr int kMinimumTurnsBetweenProductions = 1;
	RobotFactory(const Position& topLeftPosition, int turnsBetweenProductions,
		Robot::Faction producedRobotsFaction, const AbilityFactory& abilityFactory,
		RandomSource& randomSource);

	const Position& GetTopLeftPosition() const;
	bool Occupies(const Position& position) const;
	std::vector<Position> GetOccupiedPositions() const;

	int GetTurnsUntilNextProduction() const;
	Robot* TryProduceRobot(GameField& field);

private:
	static constexpr int kProducedRobotMaximumHealth = 60;
	static constexpr int kProducedRobotAttackPower = 12;
	static constexpr int kProducedRobotMaximumEnergy = 30;
	static constexpr int kProducedRobotSpeed = 3;
	static constexpr int kProducedRobotExperienceForRankUp = 30;

	std::optional<Position> FindFreeAdjacentPosition(const GameField& field) const;
	std::unique_ptr<Robot> CreateRobot() const;

	Position top_left_position_;
	int turns_between_productions_;
	Robot::Faction produced_robots_faction_;
	int turns_since_last_production_;
	const AbilityFactory& ability_factory_;
	RandomSource& random_source_;
	std::vector<std::unique_ptr<Robot>> produced_robots_;
};

#endif