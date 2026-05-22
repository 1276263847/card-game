#pragma once

#include "IMatchRule.h"

class AdjacentRankRule : public IMatchRule {
public:
	bool isMatch(const Card& a, const Card& b) const override {
		return std::abs(a.rankValue() - b.rankValue()) == 1;
	}
};
