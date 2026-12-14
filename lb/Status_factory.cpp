#include "status_factory.h"

#include "burning_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slowdown_status.h"

StatusFactory::StatusFactory() {
	registry_.Register(Kind::kSlowdown, [] { return std::make_unique<SlowdownStatus>(kSlowdownTurns); });
	registry_.Register(Kind::kOverload, [] { return std::make_unique<OverloadStatus>(); });
	registry_.Register(Kind::kBurning, [] { return std::make_unique<BurningStatus>(kBurningTurns); });
	registry_.Register(Kind::kShield, [] { return std::make_unique<ShieldStatus>(kShieldPoints); });
}

std::unique_ptr<Status> StatusFactory::Create(Kind kind) const {
	return registry_.Create(kind);
}

std::vector<StatusFactory::Kind> StatusFactory::GetAllKinds() const {
	return registry_.GetAllKinds();
}