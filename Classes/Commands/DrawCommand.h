#pragma once

#include "ICommand.h"
#include "cocos2d.h"

class CardSprite;
class PileManager;

class DrawCommand : public ICommand {
public:
	DrawCommand(CardSprite* card,
	            int fromReserveIndex,
	            PileManager* pileManager,
	            const cocos2d::Vec2& originPos);

	void undo() override;

private:
	CardSprite* _card;
	int _fromReserveIndex;
	PileManager* _pileManager;
	cocos2d::Vec2 _originPos;
};
