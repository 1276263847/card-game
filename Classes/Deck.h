#pragma once

#include "View/CardSprite.h"
#include <vector>

class Deck
{
public:
	Deck();
	~Deck();

	void initDeck();
	void shuffle();
	CardSprite* dealCard();
	std::vector<CardSprite*> dealCards(int count);

	int getRemainingCount() const { return static_cast<int>(_cards.size()); }
	bool isEmpty() const { return _cards.empty(); }

private:
	std::vector<CardSprite*> _cards;
};
