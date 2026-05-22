#pragma once

#include "Data/Card.h"

class IMatchRule {
public:
	virtual ~IMatchRule() = default;
	virtual bool isMatch(const Card& a, const Card& b) const = 0;
};
