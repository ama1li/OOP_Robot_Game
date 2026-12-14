#ifndef STATUS_FACTORY_H_
#define STATUS_FACTORY_H_

#include <cstdint>
#include <memory>
#include <vector>

#include "kind_registry.h"
#include "status.h"

class StatusFactory {
public:
	enum class Kind : std::uint8_t {
		kSlowdown,
		kOverload,
		kBurning,
		kShield
	};

	StatusFactory();
	std::unique_ptr<Status> Create(Kind kind) const;
	std::vector<Kind> GetAllKinds() const;

private:
	static constexpr int kSlowdownTurns = 1;
	static constexpr int kBurningTurns = 3;
	static constexpr int kShieldPoints = 15;

	KindRegistry<Kind, Status> registry_;
};

#endif