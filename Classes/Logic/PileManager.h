#pragma once

#include <vector>

class CardSprite;

class PileManager {
public:
	// --- reserve pile ---
	void reservePush(CardSprite* card);
	CardSprite* reservePop();
	void reserveInsertAt(int index, CardSprite* card);
	CardSprite* reserveTop() const;
	bool reserveEmpty() const;
	int  reserveSize() const;
	const std::vector<CardSprite*>& getReserveCards() const { return _reserveCards; }

	// --- discard pile ---
	void discardPush(CardSprite* card);
	CardSprite* discardPop();
	CardSprite* discardTop() const;
	bool discardEmpty() const;
	int  discardSize() const;

private:
	std::vector<CardSprite*> _reserveCards;
	std::vector<CardSprite*> _discardCards;
};
