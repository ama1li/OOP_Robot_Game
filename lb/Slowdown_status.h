#ifndef SLOWDOWN_STATUS_H_
#define SLOWDOWN_STATUS_H_

#include <string>

#include "base_status.h"
class SlowdownStatus : public BaseStatus<SlowdownStatus> {
public:
	static constexpr int kMinimumTurns = 1;

	explicit SlowdownStatus(int turns);

	std::string Describe() const override;
	bool IsExpired() const override;
	bool BlocksMovement() const override;
	int ProcessTurnEnd() override;

protected:
	void MergeWith(const SlowdownStatus& other) override;

private:
	int remaining_turns_;
	bool is_waiting_for_next_turn_;
};

#endif