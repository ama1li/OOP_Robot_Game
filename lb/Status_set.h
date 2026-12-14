#ifndef STATUS_SET_H_
#define STATUS_SET_H_

#include <memory>
#include <string>
#include <vector>

#include "status.h"
class StatusSet {
public:
	bool Add(std::unique_ptr<Status> status);

	bool BlocksMovement() const;
	bool BlockAbilityUse();
	int AbsorbDamage(int damage);
	int ProcessTurnEnd();

	std::vector<std::string> Describe() const;

private:
	void RemoveExpiredStatuses();

	std::vector<std::unique_ptr<Status>> statuses_;
};

#endif
