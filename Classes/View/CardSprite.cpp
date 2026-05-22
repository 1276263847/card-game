#include "CardSprite.h"

USING_NS_CC;

CardSprite* CardSprite::createWithCard(const Card& cardData)
{
	CardSprite* sprite = new (std::nothrow) CardSprite();
	if (sprite && sprite->initWithCard(cardData)) {
		sprite->autorelease();
		return sprite;
	}
	CC_SAFE_DELETE(sprite);
	return nullptr;
}

bool CardSprite::initWithCard(const Card& cardData)
{
	_cardData = cardData;
	_isFlipping = false;

	if (!initWithFile("res/res/card_general.png")) {
		return false;
	}

	setAnchorPoint(Vec2(0.5f, 0.5f));

	if (!loadNumberSprite()) return false;
	if (!loadSuitSprite()) return false;

	_numberSprite->setVisible(_cardData.faceUp);
	_suitSprite->setVisible(_cardData.faceUp);

	return true;
}

void CardSprite::setFaceUpInstant(bool faceUp)
{
	_cardData.faceUp = faceUp;
	if (_numberSprite) _numberSprite->setVisible(faceUp);
	if (_suitSprite) _suitSprite->setVisible(faceUp);
}

void CardSprite::flip()
{
	if (_isFlipping) return;
	_isFlipping = true;

	_cardData.faceUp = !_cardData.faceUp;

	auto toggleVisible = CallFunc::create([this]() {
		_numberSprite->setVisible(_cardData.faceUp);
		if (_suitSprite) _suitSprite->setVisible(_cardData.faceUp);
		_isFlipping = false;
	});

	auto seq = Sequence::create(
		ScaleTo::create(0.15f, 0.0f, 1.0f),
		toggleVisible,
		ScaleTo::create(0.15f, 1.0f, 1.0f),
		nullptr
	);
	this->runAction(seq);
}

bool CardSprite::loadNumberSprite()
{
	std::string path = "res/res/number/big_" + _cardData.colorPrefix() + "_" + _cardData.rankString() + ".png";
	_numberSprite = Sprite::create(path);
	if (!_numberSprite) return false;
	const Size cardSize = getContentSize();
	_numberSprite->setPosition(Vec2(cardSize.width * 0.38f, cardSize.height * 0.52f));
	this->addChild(_numberSprite, 2);
	return true;
}

bool CardSprite::loadSuitSprite()
{
	std::string suitPath;
	switch (_cardData.suit) {
	case CardSuit::HEARTS:   suitPath = "res/res/suits/heart.png"; break;
	case CardSuit::DIAMONDS: suitPath = "res/res/suits/diamond.png"; break;
	case CardSuit::CLUBS:    suitPath = "res/res/suits/club.png"; break;
	case CardSuit::SPADES:   suitPath = "res/res/suits/spade.png"; break;
	default: return false;
	}
	_suitSprite = Sprite::create(suitPath);
	if (!_suitSprite) return false;
	const Size cardSize = getContentSize();
	_suitSprite->setAnchorPoint(Vec2(1.0f, 1.0f));
	_suitSprite->setPosition(Vec2(cardSize.width - 10, cardSize.height - 10));
	_suitSprite->setScale(0.45f);
	this->addChild(_suitSprite, 3);
	return true;
}
