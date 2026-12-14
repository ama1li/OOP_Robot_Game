#include "status_set.h"

#include <algorithm>
#include <utility>

bool StatusSet::Add(std::unique_ptr<Status> status) {
	if (status == nullptr || status->IsExpired()) {
		return false;
	}
	for (const std::unique_ptr<Status>& existingStatus : statuses_) {
		if (existingStatus->Merge(*status)) {
			return true;
		}
	}
	statuses_.push_back(std::move(status));
	return true;
}

bool StatusSet::BlocksMovement() const {
	return std::any_of(statuses_.begin(), statuses_.end(),
		[](const std::unique_ptr<Status>& status) { return status->BlocksMovement(); });
}

bool StatusSet::BlockAbilityUse() {
	bool isBlocked = false;
	for (const std::unique_ptr<Status>& status : statuses_) {
		isBlocked = status->BlockAbilityUse() || isBlocked;
	}
	RemoveExpiredStatuses();
	return isBlocked;
}

int StatusSet::AbsorbDamage(int damage) {
	if (damage <= 0) {
		return 0;
	}
	int remainingDamage = damage;
	for (const std::unique_ptr<Status>& status : statuses_) {
		remainingDamage = status->AbsorbDamage(remainingDamage);
	}
	RemoveExpiredStatuses();
	return remainingDamage;
}

int StatusSet::ProcessTurnEnd() {
	int totalDamage = 0;
	for (const std::unique_ptr<Status>& status : statuses_) {
		totalDamage += status->ProcessTurnEnd();
	}
	RemoveExpiredStatuses();
	return totalDamage;
}

std::vector<std::string> StatusSet::Describe() const {
	std::vector<std::string> descriptions;
	for (const std::unique_ptr<Status>& status : statuses_) {
		descriptions.push_back(status->Describe());
	}
	return descriptions;
}

void StatusSet::RemoveExpiredStatuses() {
	statuses_.erase(std::remove_if(statuses_.begin(), statuses_.end(),
		[](const std::unique_ptr<Status>& status) { return status->IsExpired(); }),
		statuses_.end());
}