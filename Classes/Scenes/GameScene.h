#pragma once

#include "cocos2d.h"
#include "Data/Card.h"
#include "Data/GameConfig.h"

class Deck;
class BoardLogic;
class PileManager;
class UndoManager;
class IMatchRule;
class DeckView;
class CardSprite;

class GameScene : public cocos2d::Scene
{
public:
	static cocos2d::Scene* createScene();
	virtual bool init();
	virtual ~GameScene();

	void menuCloseCallback(cocos2d::Ref* pSender);
	void onUndoClicked(cocos2d::Ref* pSender);
	bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);

	CREATE_FUNC(GameScene);

private:
	// Model
	Deck* _deck;

	// Logic
	BoardLogic* _boardLogic;
	PileManager* _pileManager;
	UndoManager* _undoManager;
	IMatchRule* _matchRule;

	// View
	DeckView* _deckView;

	void setupUI();
	void onBoardCardClicked(CardSprite* card);
	void onReserveClicked();
};
