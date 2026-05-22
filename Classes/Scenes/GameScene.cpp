#include "GameScene.h"
#include "Deck.h"
#include "Logic/BoardLogic.h"
#include "Logic/PileManager.h"
#include "Logic/UndoManager.h"
#include "Logic/AdjacentRankRule.h"
#include "View/CardSprite.h"
#include "View/DeckView.h"
#include "Commands/MatchCommand.h"
#include "Commands/DrawCommand.h"

USING_NS_CC;

Scene* GameScene::createScene()
{
	return GameScene::create();
}

GameScene::~GameScene()
{
	delete _deck;
	delete _boardLogic;
	delete _pileManager;
	delete _undoManager;
	delete _matchRule;
}

bool GameScene::init()
{
	if (!Scene::init())
		return false;

	// --- create Model ---
	_deck = new Deck();
	_deck->initDeck();
	_deck->shuffle();

	// --- create Logic ---
	_boardLogic = new BoardLogic();
	_boardLogic->initColumns(GameConfig::BOARD_COLS);

	_pileManager = new PileManager();
	_undoManager = new UndoManager();
	_matchRule = new AdjacentRankRule();

	// --- create View ---
	_deckView = DeckView::create(_deck, _boardLogic, _pileManager);
	this->addChild(_deckView, 0);
	_deckView->createBackgrounds();

	// --- deal cards ---
	_deckView->setupBoard();
	_deckView->setupReserve();
	_deckView->setupDiscard();

	// --- UI buttons ---
	setupUI();

	// --- touch listener ---
	auto listener = EventListenerTouchOneByOne::create();
	listener->setSwallowTouches(true);
	listener->onTouchBegan = CC_CALLBACK_2(GameScene::onTouchBegan, this);
	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

	return true;
}

void GameScene::setupUI()
{
	auto visibleSize = Director::getInstance()->getVisibleSize();
	Vec2 origin = Director::getInstance()->getVisibleOrigin();

	// Close button (top-right)
	auto closeItem = MenuItemImage::create(
		"CloseNormal.png",
		"CloseSelected.png",
		CC_CALLBACK_1(GameScene::menuCloseCallback, this));

	if (closeItem && closeItem->getContentSize().width > 0) {
		float x = origin.x + visibleSize.width - closeItem->getContentSize().width / 2;
		float y = origin.y + visibleSize.height - closeItem->getContentSize().height / 2;
		closeItem->setPosition(Vec2(x, y));
	}

	// Undo button
	auto undoLabel = Label::createWithSystemFont("Undo", "Arial", 28);
	auto undoItem = MenuItemLabel::create(undoLabel, CC_CALLBACK_1(GameScene::onUndoClicked, this));
	undoItem->setPosition(Vec2(origin.x + visibleSize.width - 60, origin.y + visibleSize.height - 70));

	auto menu = Menu::create(closeItem, undoItem, NULL);
	menu->setPosition(Vec2::ZERO);
	this->addChild(menu, 10);
}

// ==================== touch dispatch ====================

bool GameScene::onTouchBegan(Touch* touch, Event* event)
{
	// 1. Check board top cards (face-up only)
	for (int col = 0; col < GameConfig::BOARD_COLS; ++col) {
		CardSprite* topCard = _boardLogic->getTopCard(col);
		if (!topCard || !topCard->isFaceUp()) continue;

		Vec2 localPoint = topCard->convertTouchToNodeSpace(touch);
		Rect localRect = Rect(0, 0,
			topCard->getContentSize().width,
			topCard->getContentSize().height);
		if (localRect.containsPoint(localPoint)) {
			onBoardCardClicked(topCard);
			return true;
		}
	}

	// 2. Check reserve top card
	if (!_pileManager->reserveEmpty()) {
		CardSprite* topReserve = _pileManager->reserveTop();
		Vec2 localPoint = topReserve->convertTouchToNodeSpace(touch);
		Rect localRect = Rect(0, 0,
			topReserve->getContentSize().width,
			topReserve->getContentSize().height);
		if (localRect.containsPoint(localPoint)) {
			onReserveClicked();
			return true;
		}
	}

	return false;
}

// ==================== board card click (match vs discard top) ====================

void GameScene::onBoardCardClicked(CardSprite* card)
{
	CardSprite* discardTop = _pileManager->discardTop();
	if (!discardTop) return;

	if (!_matchRule->isMatch(card->getCard(), discardTop->getCard())) return;

	int col = _boardLogic->findColumn(card);
	if (col < 0) return;

	Vec2 originPos = card->getPosition();

	// Record which card will be auto-flipped
	_boardLogic->removeCard(col, card);
	CardSprite* flipped = _boardLogic->getTopCard(col);

	// Move to discard
	int newIndex = _pileManager->discardSize();
	_pileManager->discardPush(card);
	card->setLocalZOrder(GameConfig::ZORDER_DISCARD_BASE + newIndex);

	// Animate
	auto move = MoveTo::create(GameConfig::ANIM_MATCH_MOVE, _deckView->getDiscardPos());
	auto ease = EaseBackIn::create(move);
	auto onDone = CallFunc::create([this, col]() {
		// Auto-flip exposed card
		CardSprite* top = _boardLogic->getTopCard(col);
		if (top && !top->isFaceUp()) {
			top->flip();
		}
	});
	card->runAction(Sequence::create(ease, onDone, nullptr));

	// Push undo command
	_undoManager->pushCommand(
		new MatchCommand(card, col, flipped, _boardLogic, _pileManager, originPos));
}

// ==================== reserve click (draw to discard) ====================

void GameScene::onReserveClicked()
{
	if (_pileManager->reserveEmpty()) return;

	CardSprite* card = _pileManager->reserveTop();
	Vec2 originPos = card->getPosition();
	int originIdx = _pileManager->reserveSize() - 1;

	_pileManager->reservePop();

	// Move to discard
	int newIndex = _pileManager->discardSize();
	_pileManager->discardPush(card);
	card->setLocalZOrder(GameConfig::ZORDER_DISCARD_BASE + newIndex);

	// Animate to discard + mid-air flip
	auto move = MoveTo::create(GameConfig::ANIM_DRAW_MOVE, _deckView->getDiscardPos());
	auto flipDelay = Sequence::create(
		DelayTime::create(GameConfig::ANIM_MIDAIR_FLIP_DELAY),
		CallFunc::create([card]() { card->flip(); }),
		nullptr
	);
	auto spawn = Spawn::create(move, flipDelay, nullptr);
	card->runAction(spawn);

	// Push undo command
	_undoManager->pushCommand(
		new DrawCommand(card, originIdx, _pileManager, originPos));
}

// ==================== undo ====================

void GameScene::onUndoClicked(Ref* pSender)
{
	if (_undoManager->canUndo()) {
		_undoManager->undoLast();
	}
}

// ==================== misc ====================

void GameScene::menuCloseCallback(Ref* pSender)
{
	Director::getInstance()->end();
}
