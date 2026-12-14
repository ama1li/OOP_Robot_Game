#ifndef OVERLOAD_STATUS_H_
#define OVERLOAD_STATUS_H_

#include <string>

#include "base_status.h"

class OverloadStatus : public BaseStatus<OverloadStatus> {
public:
	OverloadStatus();

	std::string Describe() const override;
	bool IsExpired() const override;
	bool BlockAbilityUse() override;

protected:
	void MergeWith(const OverloadStatus& other) override;

private:
	bool is_spent_;
};

#endif