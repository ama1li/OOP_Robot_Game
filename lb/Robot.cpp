#include "robot.h"

#include <utility>
#include <algorithm>

Robot::Robot(std::string name, Faction faction, int maximumHealth, int attackPower,
	int maximumEnergy, int speed, int experienceForRankUp)
	: name_(name.empty() ? std::string(kDefaultName) : std::move(name)),
	faction_(faction),
	rank_(1),
	attack_power_(kMinimumAttackPower),
	health_(maximumHealth),
	energy_(maximumEnergy),
	speed_(kMinimumSpeed),
	experience_(experienceForRankUp, 0),
	unspent_ability_points_(0) {
	// An invalid value keeps the minimum set above.
	SetAttackPower(attackPower);
	SetSpeed(speed);
}

const std::string& Robot::GetName() const {
	return name_;
}

Robot::Faction Robot::GetFaction() const {
	return faction_;
}

int Robot::GetRank() const {
	return rank_;
}

int Robot::GetHealth() const {
	return health_.GetCurrentValue();
}

int Robot::GetMaximumHealth() const {
	return health_.GetMaximumValue();
}

int Robot::GetAttackPower() const {
	return attack_power_;
}

int Robot::GetEnergy() const {
	return energy_.GetCurrentValue();
}

int Robot::GetMaximumEnergy() const {
	return energy_.GetMaximumValue();
}

int Robot::GetSpeed() const {
	return speed_;
}

int Robot::GetExperience() const {
	return experience_.GetCurrentValue();
}

int Robot::GetExperienceForRankUp() const {
	return experience_.GetMaximumValue();
}

bool Robot::IsAlive() const {
	return !health_.IsEmpty();
}

bool Robot::IsEnemyOf(const Robot& other) const {
	return faction_ != other.faction_;
}

int Robot::TakeDamage(int damage) {
	return health_.Decrease(statuses_.AbsorbDamage(damage));
}

int Robot::RestoreHealth(int amount) {
	return health_.Increase(amount);
}

int Robot::SpendEnergy(int amount) {
	return energy_.Decrease(amount);
}

int Robot::RestoreEnergy(int amount) {
	return energy_.Increase(amount);
}

bool Robot::SetAttackPower(int newAttackPower) {
	if (newAttackPower < kMinimumAttackPower) {
		return false;
	}
	attack_power_ = newAttackPower;
	return true;
}

bool Robot::SetSpeed(int newSpeed) {
	if (newSpeed < kMinimumSpeed) {
		return false;
	}
	speed_ = newSpeed;
	return true;
}

void Robot::GainExperience(int amount) {
	if (amount <= 0) {
		return;
	}
	int remainingExperience = amount;
	do {
		remainingExperience -= experience_.Increase(remainingExperience);
		if (experience_.IsFull()) {
			RankUp();
		}
	} while (remainingExperience > 0);
}

void Robot::InteractWith(Robot& other) {
	if (!IsAlive() || !other.IsAlive()) {
		return;
	}
	if (IsEnemyOf(other)) {
		Attack(other);
	}
	else {
		HealAlly(other);
	}
}

int Robot::InflictDamage(Robot& target, int damage) {
	const int lostHealth = target.TakeDamage(damage);
	if (IsEnemyOf(target)) {
		GainExperience(lostHealth);
	}
	return lostHealth;
}

AbilitySet& Robot::GetAbilities() {
	return abilities_;
}

const AbilitySet& Robot::GetAbilities() const {
	return abilities_;
}

StatusSet& Robot::GetStatuses() {
	return statuses_;
}

const StatusSet& Robot::GetStatuses() const {
	return statuses_;
}

int Robot::GetUnspentAbilityPoints() const {
	return unspent_ability_points_;
}

bool Robot::SpendAbilityPoint() {
	if (unspent_ability_points_ <= 0) {
		return false;
	}
	--unspent_ability_points_;
	return true;
}

int Robot::ProcessStatusesAtTurnEnd() {
	const int statusDamage = statuses_.ProcessTurnEnd();
	TakeDamage(statusDamage);
	return statusDamage;
}

void Robot::Attack(Robot& enemy) {
	InflictDamage(enemy, attack_power_);
}

void Robot::HealAlly(Robot& ally) {
	ally.RestoreHealth(kAllyHealAmount);
}

void Robot::RankUp() {
	++rank_;
	unspent_ability_points_ += kAbilityPointsPerRank;
	GrowStat(health_, kHealthGrowthPerRank);
	GrowStat(energy_, kEnergyGrowthPerRank);
	speed_ += kSpeedGrowthPerRank;
	attack_power_ += kAttackGrowthPerRank;

	// The requirement never drops below 1, so SetMaximumValue always succeeds here.
	const int newExperienceRequirement =
		static_cast<int>(std::min(1000000000LL, static_cast<long long>(experience_.GetMaximumValue())
			* kExperienceRequirementPercentPerRank / 100));
	experience_.SetMaximumValue(newExperienceRequirement);
	experience_.Empty();
}

void Robot::GrowStat(BoundedStat& stat, int growth) {
	// The growth is positive, so the new maximum is always valid.
	stat.SetMaximumValue(stat.GetMaximumValue() + growth);
	stat.Increase(growth);
}

void Robot::PrepareNextLevel() {
	energy_.Increase(energy_.GetMaximumValue());
	statuses_ = StatusSet();
}

void Robot::TransferProgressFrom(Robot& other) {
	if (this != &other) {
		std::swap(*this, other);
	}
}
