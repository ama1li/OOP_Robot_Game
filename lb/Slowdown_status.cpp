#include "slowdown_status.h"

#include <algorithm>

SlowdownStatus::SlowdownStatus(int turns)
	: remaining_turns_(std::max(kMinimumTurns, turns)),
	is_waiting_for_next_turn_(true) {
}

std::string SlowdownStatus::Describe() const {
	return "Slowdown (" + std::to_string(remaining_turns_) + " turns)";
}

bool SlowdownStatus::IsExpired() const {
	return remaining_turns_ <= 0;
}

bool SlowdownStatus::BlocksMovement() const {
	return true;
}

int SlowdownStatus::ProcessTurnEnd() {
	if (is_waiting_for_next_turn_) {
		is_waiting_for_next_turn_ = false;
		return 0;
	}
	--remaining_turns_;
	return 0;
}

void SlowdownStatus::MergeWith(const SlowdownStatus& other) {
	remaining_turns_ += other.remaining_turns_;
}