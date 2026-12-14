#ifndef BURNING_STATUS_H_
#define BURNING_STATUS_H_

#include <string>

#include "base_status.h"

class BurningStatus : public BaseStatus<BurningStatus> {
public:
	static constexpr int kMinimumTurns = 1;
	static constexpr int kDamagePerTurn = 2;

	explicit BurningStatus(int turns);

	std::string Describe() const override;
	bool IsExpired() const override;
	int ProcessTurnEnd() override;

protected:
	void MergeWith(const BurningStatus& other) override;

private:
	int remaining_turns_;
};

#endif