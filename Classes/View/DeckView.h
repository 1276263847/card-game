#pragma once

#include "cocos2d.h"
#include "Data/Card.h"
#include "Data/GameConfig.h"
#include <vector>

class CardSprite;
class Deck;
class BoardLogic;
class PileManager;

class DeckView : public cocos2d::Node
{
public:
	static DeckView* create(Deck* deck, BoardLogic* boardLogic, PileManager* pileManager);
	virtual bool init(Deck* deck, BoardLogic* boardLogic, PileManager* pileManager);

	// Setup: deal cards to board / reserve / discard
	void setupBoard();
	void setupReserve();
	void setupDiscard();

	// Layout helpers
	cocos2d::Vec2 getBoardCardPos(int col, int row) const;
	cocos2d::Vec2 getReserveCardPos(int index) const;
	cocos2d::Vec2 getDiscardPos() const;

	// Background layers
	void createBackgrounds();

private:
	Deck* _deck;
	BoardLogic* _boardLogic;
	PileManager* _pileManager;
};
