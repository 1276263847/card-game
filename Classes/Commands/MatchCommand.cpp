#include "MatchCommand.h"
#include "View/CardSprite.h"
#include "Logic/BoardLogic.h"
#include "Logic/PileManager.h"

USING_NS_CC;

MatchCommand::MatchCommand(CardSprite* card,
                           int fromCol,
                           CardSprite* flippedCard,
                           BoardLogic* boardLogic,
                           PileManager* pileManager,
                           const Vec2& originPos)
	: _card(card)
	, _fromCol(fromCol)
	, _flippedCard(flippedCard)
	, _boardLogic(boardLogic)
	, _pileManager(pileManager)
	, _originPos(originPos)
{
}

void MatchCommand::undo()
{
	// Remove from discard
	_pileManager->discardPop();

	// Flip the auto-flipped card back face-down
	if (_flippedCard) {
		_flippedCard->setFaceUpInstant(false);
	}

	// Restore card to its original column
	_boardLogic->addCard(_fromCol, _card);
	_card->setLocalZOrder((int)_boardLogic->getColumn(_fromCol).size() - 1);

	// Animate back to original board position
	auto move = MoveTo::create(0.35f, _originPos);
	_card->runAction(EaseSineInOut::create(move));
}
