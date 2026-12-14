#include "bounded_stat.h"

#include <algorithm>

BoundedStat::BoundedStat(int maximumValue)
	: maximum_value_(std::max(kMinimumMaximumValue, maximumValue)),
	current_value_(maximum_value_) {
}

BoundedStat::BoundedStat(int maximumValue, int currentValue)
	: maximum_value_(std::max(kMinimumMaximumValue, maximumValue)),
	current_value_(std::clamp(currentValue, 0, maximum_value_)) {
}

int BoundedStat::GetCurrentValue() const {
	return current_value_;
}

int BoundedStat::GetMaximumValue() const {
	return maximum_value_;
}

bool BoundedStat::IsEmpty() const {
	return current_value_ == 0;
}

bool BoundedStat::IsFull() const {
	return current_value_ == maximum_value_;
}

int BoundedStat::Increase(int amount) {
	if (amount < 0) {
		return 0;
	}
	const int actualChange = std::min(amount, maximum_value_ - current_value_);
	current_value_ += actualChange;
	return actualChange;
}

int BoundedStat::Decrease(int amount) {
	if (amount < 0) {
		return 0;
	}
	const int actualChange = std::min(amount, current_value_);
	current_value_ -= actualChange;
	return actualChange;
}

bool BoundedStat::SetMaximumValue(int newMaximumValue) {
	if (newMaximumValue < kMinimumMaximumValue) {
		return false;
	}
	maximum_value_ = newMaximumValue;
	current_value_ = std::min(current_value_, maximum_value_);
	return true;
}

void BoundedStat::Empty() {
	current_value_ = 0;
}