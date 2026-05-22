#include "DrawCommand.h"
#include "View/CardSprite.h"
#include "Logic/PileManager.h"

USING_NS_CC;

DrawCommand::DrawCommand(CardSprite* card,
                         int fromReserveIndex,
                         PileManager* pileManager,
                         const Vec2& originPos)
	: _card(card)
	, _fromReserveIndex(fromReserveIndex)
	, _pileManager(pileManager)
	, _originPos(originPos)
{
}

void DrawCommand::undo()
{
	// Remove from discard
	_pileManager->discardPop();

	// Flip back face-down
	_card->setFaceUpInstant(false);

	// Reinsert at original reserve index
	_pileManager->reserveInsertAt(_fromReserveIndex, _card);

	// Update zOrder for all cards from the insertion point onwards
	const auto& reserveCards = _pileManager->getReserveCards();
	for (int i = _fromReserveIndex; i < (int)reserveCards.size(); ++i) {
		reserveCards[i]->setLocalZOrder(50 + i);
	}

	// Animate back to original reserve position
	auto move = MoveTo::create(0.4f, _originPos);
	_card->runAction(EaseSineInOut::create(move));
}
