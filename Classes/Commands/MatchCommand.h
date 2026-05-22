#pragma once

#include "ICommand.h"
#include "cocos2d.h"

class CardSprite;
class BoardLogic;
class PileManager;

class MatchCommand : public ICommand {
public:
	MatchCommand(CardSprite* card,
	             int fromCol,
	             CardSprite* flippedCard,
	             BoardLogic* boardLogic,
	             PileManager* pileManager,
	             const cocos2d::Vec2& originPos);

	void undo() override;

private:
	CardSprite* _card;
	int _fromCol;
	CardSprite* _flippedCard;
	BoardLogic* _boardLogic;
	PileManager* _pileManager;
	cocos2d::Vec2 _originPos;
};
