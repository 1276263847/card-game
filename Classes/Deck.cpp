#include "Deck.h"
#include <random>
#include <algorithm>

USING_NS_CC;

Deck::Deck()
{
}

Deck::~Deck()
{
	for (CardSprite* card : _cards) {
		card->release();
	}
	_cards.clear();
}

void Deck::initDeck()
{
	for (CardSprite* card : _cards) {
		card->release();
	}
	_cards.clear();
	_cards.reserve(52);

	const CardSuit suits[] = {
		CardSuit::HEARTS, CardSuit::DIAMONDS,
		CardSuit::CLUBS,  CardSuit::SPADES
	};

	const CardRank ranks[] = {
		CardRank::A,  CardRank::R2, CardRank::R3,
		CardRank::R4, CardRank::R5, CardRank::R6,
		CardRank::R7, CardRank::R8, CardRank::R9,
		CardRank::R10, CardRank::J,  CardRank::Q,
		CardRank::K
	};

	for (auto suit : suits) {
		for (auto rank : ranks) {
			CardSprite* card = CardSprite::createWithCard(Card(suit, rank, false));
			if (card) {
				card->retain();
				card->removeFromParent();
				_cards.push_back(card);
			}
		}
	}
}

void Deck::shuffle()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::shuffle(_cards.begin(), _cards.end(), gen);
}

CardSprite* Deck::dealCard()
{
	if (_cards.empty()) return nullptr;
	CardSprite* card = _cards.back();
	_cards.pop_back();
	card->autorelease();
	return card;
}

std::vector<CardSprite*> Deck::dealCards(int count)
{
	std::vector<CardSprite*> result;
	result.reserve(count);
	for (int i = 0; i < count && !_cards.empty(); ++i) {
		result.push_back(dealCard());
	}
	return result;
}
