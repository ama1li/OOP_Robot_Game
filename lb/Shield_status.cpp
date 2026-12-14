#include "shield_status.h"

#include <algorithm>

ShieldStatus::ShieldStatus(int points)
	: remaining_points_(std::max(kMinimumPoints, points)) {
}

std::string ShieldStatus::Describe() const {
	return "Shield (" + std::to_string(remaining_points_) + ")";
}

bool ShieldStatus::IsExpired() const {
	return remaining_points_ <= 0;
}

int ShieldStatus::AbsorbDamage(int damage) {
	const int absorbedDamage = std::min(remaining_points_, damage);
	remaining_points_ -= absorbedDamage;
	return damage - absorbedDamage;
}

void ShieldStatus::MergeWith(const ShieldStatus& other) {
	remaining_points_ += other.remaining_points_;
}