#include "ability_factory.h"

#include "area_strike_ability.h"
#include "heal_ability.h"
#include "random_source.h"
#include "ranged_strike_ability.h"
#include "teleport_ability.h"

AbilityFactory::AbilityFactory()
	: enemy_kinds_({ Kind::kHeal, Kind::kTeleport }) {
	registry_.Register(Kind::kAreaStrike, [] { return std::make_unique<AreaStrikeAbility>(); });
	registry_.Register(Kind::kRangedStrike, [] { return std::make_unique<RangedStrikeAbility>(); });
	registry_.Register(Kind::kHeal, [] { return std::make_unique<HealAbility>(); });
	registry_.Register(Kind::kTeleport, [] { return std::make_unique<TeleportAbility>(); });
}

std::unique_ptr<Ability> AbilityFactory::Create(Kind kind) const {
	return registry_.Create(kind);
}

std::vector<AbilityFactory::Kind> AbilityFactory::GetAllKinds() const {
	return registry_.GetAllKinds();
}

std::unique_ptr<Ability> AbilityFactory::CreateRandomEnemyAbility(RandomSource& randomSource) const {
	if (enemy_kinds_.empty()) {
		return nullptr;
	}
	const int kindIndex = randomSource.NextInt(0, static_cast<int>(enemy_kinds_.size()) - 1);
	return Create(enemy_kinds_[kindIndex]);
}