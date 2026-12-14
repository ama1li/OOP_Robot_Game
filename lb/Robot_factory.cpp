#include "robot_factory.h"

#include <algorithm>
#include <string>
#include <utility>

#include "ability_factory.h"
#include "game_field.h"
#include "random_source.h"

RobotFactory::RobotFactory(const Position& topLeftPosition, int turnsBetweenProductions,
	Robot::Faction producedRobotsFaction, const AbilityFactory& abilityFactory,
	RandomSource& randomSource)
	: top_left_position_(topLeftPosition),
	turns_between_productions_(std::max(kMinimumTurnsBetweenProductions, turnsBetweenProductions)),
	produced_robots_faction_(producedRobotsFaction),
	turns_since_last_production_(0),
	ability_factory_(abilityFactory),
	random_source_(randomSource) {
}

const Position& RobotFactory::GetTopLeftPosition() const {
	return top_left_position_;
}

bool RobotFactory::Occupies(const Position& position) const {
	return position.GetRow() >= top_left_position_.GetRow()
		&& position.GetRow() < top_left_position_.GetRow() + kSideLength
		&& position.GetColumn() >= top_left_position_.GetColumn()
		&& position.GetColumn() < top_left_position_.GetColumn() + kSideLength;
}

std::vector<Position> RobotFactory::GetOccupiedPositions() const {
	std::vector<Position> occupiedPositions;
	for (int rowOffset = 0; rowOffset < kSideLength; ++rowOffset) {
		for (int columnOffset = 0; columnOffset < kSideLength; ++columnOffset) {
			occupiedPositions.push_back(top_left_position_.Shifted(rowOffset, columnOffset));
		}
	}
	return occupiedPositions;
}

int RobotFactory::GetTurnsUntilNextProduction() const {
	return std::max(0, turns_between_productions_ - turns_since_last_production_);
}

Robot* RobotFactory::TryProduceRobot(GameField& field) {
	++turns_since_last_production_;
	if (turns_since_last_production_ < turns_between_productions_) {
		return nullptr;
	}
	const std::optional<Position> spawnPosition = FindFreeAdjacentPosition(field);
	if (!spawnPosition.has_value()) {
		return nullptr;
	}
	std::unique_ptr<Robot> producedRobot = CreateRobot();
	if (!field.PlaceRobot(*producedRobot, *spawnPosition)) {
		return nullptr;
	}
	turns_since_last_production_ = 0;
	produced_robots_.push_back(std::move(producedRobot));
	return produced_robots_.back().get();
}

std::optional<Position> RobotFactory::FindFreeAdjacentPosition(const GameField& field) const {
	for (int row = top_left_position_.GetRow() - 1;
		row <= top_left_position_.GetRow() + kSideLength; ++row) {
		for (int column = top_left_position_.GetColumn() - 1;
			column <= top_left_position_.GetColumn() + kSideLength; ++column) {
			const Position candidatePosition(row, column);
			if (field.IsFree(candidatePosition)) {
				return candidatePosition;
			}
		}
	}
	return std::nullopt;
}

std::unique_ptr<Robot> RobotFactory::CreateRobot() const {
	std::unique_ptr<Robot> robot = std::make_unique<Robot>(
		"F" + std::to_string(produced_robots_.size() + 1), produced_robots_faction_,
		kProducedRobotMaximumHealth, kProducedRobotAttackPower, kProducedRobotMaximumEnergy,
		kProducedRobotSpeed, kProducedRobotExperienceForRankUp);
	robot->GetAbilities().Learn(ability_factory_.CreateRandomEnemyAbility(random_source_));
	return robot;
}