#pragma once

#include "cocos2d.h"
#include "Data/Card.h"

class CardSprite : public cocos2d::Sprite
{
public:
	static CardSprite* createWithCard(const Card& cardData);
	virtual bool initWithCard(const Card& cardData);

	void flip();
	void setFaceUpInstant(bool faceUp);

	const Card& getCard() const { return _cardData; }
	Card& getCard() { return _cardData; }
	bool isFaceUp() const { return _cardData.faceUp; }

private:
	Card _cardData;
	bool _isFlipping;
	cocos2d::Sprite* _numberSprite;
	cocos2d::Sprite* _suitSprite;

	bool loadNumberSprite();
	bool loadSuitSprite();
};
