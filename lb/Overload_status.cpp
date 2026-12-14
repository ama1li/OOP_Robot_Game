#include "overload_status.h"

OverloadStatus::OverloadStatus()
	: is_spent_(false) {
}

std::string OverloadStatus::Describe() const {
	return "Overload";
}

bool OverloadStatus::IsExpired() const {
	return is_spent_;
}

bool OverloadStatus::BlockAbilityUse() {
	is_spent_ = true;
	return true;
}

void OverloadStatus::MergeWith(const OverloadStatus&) {
}