#ifndef STATUS_H_
#define STATUS_H_

#include <string>

class Status {
public:
	virtual ~Status() = 0;

	virtual std::string Describe() const = 0;
	virtual bool Merge(const Status& other) = 0;
	virtual bool IsExpired() const = 0;
	virtual bool BlocksMovement() const = 0;
	virtual bool BlockAbilityUse() = 0;
	virtual int AbsorbDamage(int damage) = 0;
	virtual int ProcessTurnEnd() = 0;
};

#endif
