#ifndef SHIELD_STATUS_H_
#define SHIELD_STATUS_H_

#include <string>

#include "base_status.h"

class ShieldStatus : public BaseStatus<ShieldStatus> {
public:
	static constexpr int kMinimumPoints = 1;

	explicit ShieldStatus(int points);

	std::string Describe() const override;
	bool IsExpired() const override;
	int AbsorbDamage(int damage) override;

protected:
	void MergeWith(const ShieldStatus& other) override;

private:
	int remaining_points_;
};

#endif