#ifndef ROBOT_H_
#define ROBOT_H_

#include <string>

#include "ability_set.h"
#include "bounded_stat.h"
#include "status_set.h"

class Robot {
public:
	enum class Faction {
		kRed,
		kBlue
	};

	// Invalid arguments are replaced so that the robot is always valid: an empty name becomes
	// kDefaultName, a negative attack power becomes kMinimumAttackPower, a non-positive speed
	// becomes kMinimumSpeed, non-positive maximums are raised by BoundedStat.
	Robot(std::string name, Faction faction, int maximumHealth, int attackPower,
		int maximumEnergy, int speed, int experienceForRankUp);

	const std::string& GetName() const;
	Faction GetFaction() const;
	int GetRank() const;
	int GetHealth() const;
	int GetMaximumHealth() const;
	int GetAttackPower() const;
	int GetEnergy() const;
	int GetMaximumEnergy() const;

	int GetSpeed() const;
	int GetExperience() const;
	int GetExperienceForRankUp() const;
	bool IsAlive() const;
	void PrepareNextLevel();
	void TransferProgressFrom(Robot& other);
	bool IsEnemyOf(const Robot& other) const;

	// The damage goes through the statuses (a shield absorbs it); the returned value
	// is the health that was really lost.
	int TakeDamage(int damage);
	int RestoreHealth(int amount);
	int SpendEnergy(int amount);
	int RestoreEnergy(int amount);
	// Return false (and change nothing) if the new value is invalid.
	bool SetAttackPower(int newAttackPower);
	bool SetSpeed(int newSpeed);
	void GainExperience(int amount);
	void InteractWith(Robot& other);
	// Hits the target and gains experience for the health it lost.
	int InflictDamage(Robot& target, int damage);

	AbilitySet& GetAbilities();
	const AbilitySet& GetAbilities() const;
	StatusSet& GetStatuses();
	const StatusSet& GetStatuses() const;

	// Every rank gives a point that a controller may spend on a new or an upgraded ability.
	int GetUnspentAbilityPoints() const;
	// Returns false if there is no point to spend.
	bool SpendAbilityPoint();

	// Lets the statuses act at the end of the turn (for example, burning damage).
	// Returns the damage dealt by the statuses before a shield absorbed any of it.
	int ProcessStatusesAtTurnEnd();

private:
	static constexpr const char* kDefaultName = "Robot";
	static constexpr int kMinimumAttackPower = 0;
	static constexpr int kMinimumSpeed = 1;
	static constexpr int kAbilityPointsPerRank = 1;
	static constexpr int kAllyHealAmount = 30;
	static constexpr int kHealthGrowthPerRank = 20;
	static constexpr int kEnergyGrowthPerRank = 10;
	static constexpr int kAttackGrowthPerRank = 3;
	static constexpr int kSpeedGrowthPerRank = 1;
	static constexpr int kExperienceRequirementPercentPerRank = 150;

	void Attack(Robot& enemy);
	void HealAlly(Robot& ally);
	void RankUp();
	void GrowStat(BoundedStat& stat, int growth);

	std::string name_;
	Faction faction_;
	int rank_;
	int attack_power_;
	BoundedStat health_;
	BoundedStat energy_;
	int speed_;
	BoundedStat experience_;
	int unspent_ability_points_;
	AbilitySet abilities_;
	StatusSet statuses_;
};

#endif
