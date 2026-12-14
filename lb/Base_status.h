#ifndef BASE_STATUS_H_
#define BASE_STATUS_H_

#include "status.h"

template <typename ConcreteStatus> 
class BaseStatus : public Status {
public:
	bool Merge(const Status& other) override {
		const ConcreteStatus* sameKindStatus = dynamic_cast<const ConcreteStatus*>(&other);
		if (sameKindStatus == nullptr) {
			return false;
		}
		MergeWith(*sameKindStatus);
		return true;
	}

	bool BlocksMovement() const override {
		return false;
	}

	bool BlockAbilityUse() override {
		return false;
	}

	int AbsorbDamage(int damage) override {
		return damage;
	}

	int ProcessTurnEnd() override {
		return 0;
	}

protected:
	virtual void MergeWith(const ConcreteStatus& other) = 0;
};

#endif