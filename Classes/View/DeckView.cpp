#include "DeckView.h"
#include "CardSprite.h"
#include "Deck.h"
#include "Logic/BoardLogic.h"
#include "Logic/PileManager.h"

USING_NS_CC;

DeckView* DeckView::create(Deck* deck, BoardLogic* boardLogic, PileManager* pileManager)
{
	DeckView* view = new (std::nothrow) DeckView();
	if (view && view->init(deck, boardLogic, pileManager)) {
		view->autorelease();
		return view;
	}
	CC_SAFE_DELETE(view);
	return nullptr;
}

bool DeckView::init(Deck* deck, BoardLogic* boardLogic, PileManager* pileManager)
{
	if (!Node::init()) return false;
	_deck = deck;
	_boardLogic = boardLogic;
	_pileManager = pileManager;
	return true;
}

void DeckView::createBackgrounds()
{
	auto visibleSize = Director::getInstance()->getVisibleSize();

	// Board background (light brown, top ~78%)
	auto boardBg = LayerColor::create(
		Color4B(GameConfig::BG_BOARD_R, GameConfig::BG_BOARD_G, GameConfig::BG_BOARD_B, 255));
	boardBg->setContentSize(Size(visibleSize.width, visibleSize.height * (1.0f - GameConfig::HAND_BG_RATIO)));
	boardBg->setPosition(Vec2(0, visibleSize.height * GameConfig::HAND_BG_RATIO));
	this->addChild(boardBg, -10);

	// Hand background (dark purple, bottom ~22%)
	auto handBg = LayerColor::create(
		Color4B(GameConfig::BG_HAND_R, GameConfig::BG_HAND_G, GameConfig::BG_HAND_B, 255));
	handBg->setContentSize(Size(visibleSize.width, visibleSize.height * GameConfig::HAND_BG_RATIO));
	handBg->setPosition(Vec2(0, 0));
	this->addChild(handBg, -10);
}

Vec2 DeckView::getBoardCardPos(int col, int row) const
{
	float x = GameConfig::BOARD_START_X + col * GameConfig::BOARD_COL_SPACING;
	float y = GameConfig::BOARD_TOP_Y - row * GameConfig::BOARD_CASCADE_OFFSET;
	return Vec2(x, y);
}

Vec2 DeckView::getReserveCardPos(int index) const
{
	return Vec2(
		GameConfig::RESERVE_BASE_X + index * GameConfig::RESERVE_X_STEP,
		GameConfig::RESERVE_BASE_Y);
}

Vec2 DeckView::getDiscardPos() const
{
	return Vec2(GameConfig::DISCARD_X, GameConfig::DISCARD_Y);
}

void DeckView::setupBoard()
{
	auto visibleSize = Director::getInstance()->getVisibleSize();
	auto dealtCards = _deck->dealCards(GameConfig::BOARD_CARD_COUNT);

	for (int col = 0; col < GameConfig::BOARD_COLS; ++col) {
		for (int row = 0; row < GameConfig::BOARD_ROWS; ++row) {
			int idx = col * GameConfig::BOARD_ROWS + row;
			CardSprite* card = dealtCards[idx];
			Vec2 targetPos = getBoardCardPos(col, row);

			card->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 2));
			card->setScale(0.5f);
			card->setOpacity(0);
			card->setLocalZOrder(row);
			card->setFaceUpInstant(false);

			this->addChild(card, 0);

			auto delay = DelayTime::create(idx * GameConfig::ANIM_DEAL_DELAY);
			auto fadeIn = FadeIn::create(GameConfig::ANIM_DEAL_FADE);
			auto move = MoveTo::create(GameConfig::ANIM_DEAL_MOVE, targetPos);
			auto scale = ScaleTo::create(GameConfig::ANIM_DEAL_MOVE, GameConfig::BOARD_CARD_SCALE);
			auto spawn = Spawn::create(fadeIn, move, scale, nullptr);
			auto seq = Sequence::create(delay, spawn, nullptr);
			card->runAction(seq);

			_boardLogic->addCard(col, card);
		}
	}

	// Flip top cards face-up after all dealing completes
	float totalDelay = GameConfig::BOARD_CARD_COUNT * GameConfig::ANIM_DEAL_DELAY + 0.4f;
	auto flipTops = CallFunc::create([this]() {
		for (int col = 0; col < GameConfig::BOARD_COLS; ++col) {
			CardSprite* top = _boardLogic->getTopCard(col);
			if (top) top->setFaceUpInstant(true);
		}
	});
	this->runAction(Sequence::create(DelayTime::create(totalDelay), flipTops, nullptr));
}

void DeckView::setupReserve()
{
	int remaining = _deck->getRemainingCount();
	auto dealtCards = _deck->dealCards(remaining);

	for (int i = 0; i < (int)dealtCards.size(); ++i) {
		CardSprite* card = dealtCards[i];

		card->setPosition(getReserveCardPos(i));
		card->setScale(GameConfig::RESERVE_CARD_SCALE);
		card->setOpacity(0);
		card->setLocalZOrder(GameConfig::ZORDER_RESERVE_BASE + i);
		card->setFaceUpInstant(false);

		this->addChild(card, 0);

		auto delay = DelayTime::create(i * GameConfig::ANIM_RESERVE_DELAY);
		auto fadeIn = FadeIn::create(GameConfig::ANIM_RESERVE_FADE);
		auto seq = Sequence::create(delay, fadeIn, nullptr);
		card->runAction(seq);

		_pileManager->reservePush(card);
	}
}

void DeckView::setupDiscard()
{
	CardSprite* card = _pileManager->reservePop();
	if (!card) return;

	card->setPosition(getDiscardPos());
	card->setLocalZOrder(GameConfig::ZORDER_DISCARD_BASE);
	card->setFaceUpInstant(true);

	_pileManager->discardPush(card);
}
