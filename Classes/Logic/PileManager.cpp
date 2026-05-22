#include "PileManager.h"
#include "View/CardSprite.h"

USING_NS_CC;

// --- reserve pile ---
void PileManager::reservePush(CardSprite* card)
{
	_reserveCards.push_back(card);
}

CardSprite* PileManager::reservePop()
{
	if (_reserveCards.empty()) return nullptr;
	CardSprite* card = _reserveCards.back();
	_reserveCards.pop_back();
	return card;
}

void PileManager::reserveInsertAt(int index, CardSprite* card)
{
	if (index < 0 || index > (int)_reserveCards.size()) return;
	_reserveCards.insert(_reserveCards.begin() + index, card);
}

CardSprite* PileManager::reserveTop() const
{
	return _reserveCards.empty() ? nullptr : _reserveCards.back();
}

bool PileManager::reserveEmpty() const { return _reserveCards.empty(); }
int  PileManager::reserveSize() const { return (int)_reserveCards.size(); }

// --- discard pile ---
void PileManager::discardPush(CardSprite* card)
{
	_discardCards.push_back(card);
}

CardSprite* PileManager::discardPop()
{
	if (_discardCards.empty()) return nullptr;
	CardSprite* card = _discardCards.back();
	_discardCards.pop_back();
	return card;
}

CardSprite* PileManager::discardTop() const
{
	return _discardCards.empty() ? nullptr : _discardCards.back();
}

bool PileManager::discardEmpty() const { return _discardCards.empty(); }
int  PileManager::discardSize() const { return (int)_discardCards.size(); }
