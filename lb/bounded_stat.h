#ifndef BOUNDED_STAT_H_
#define BOUNDED_STAT_H_

class BoundedStat {
public:
	static constexpr int kMinimumMaximumValue = 1;

	explicit BoundedStat(int maximumValue);
	BoundedStat(int maximumValue, int currentValue);

	int GetCurrentValue() const;
	int GetMaximumValue() const;
	bool IsEmpty() const;
	bool IsFull() const;
	int Increase(int amount);
	int Decrease(int amount);
	bool SetMaximumValue(int newMaximumValue);
	void Empty();

private:
	int maximum_value_;
	int current_value_;
};

#endif