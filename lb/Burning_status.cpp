#include "burning_status.h"

#include <algorithm>

BurningStatus::BurningStatus(int turns)
	: remaining_turns_(std::max(kMinimumTurns, turns)) {
}

std::string BurningStatus::Describe() const {
	return "Burning (" + std::to_string(remaining_turns_) + " turns)";
}

bool BurningStatus::IsExpired() const {
	return remaining_turns_ <= 0;
}

int BurningStatus::ProcessTurnEnd() {
	--remaining_turns_;
	return kDamagePerTurn;
}

void BurningStatus::MergeWith(const BurningStatus& other) {
	remaining_turns_ += other.remaining_turns_;
}