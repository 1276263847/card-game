#pragma once

#include <string>
#include <cmath>

enum class CardSuit { HEARTS, DIAMONDS, CLUBS, SPADES };

enum class CardRank {
	A = 1, R2, R3, R4, R5, R6, R7, R8, R9, R10, J, Q, K
};

struct Card {
	CardSuit suit;
	CardRank rank;
	bool faceUp;

	Card() : suit(CardSuit::HEARTS), rank(CardRank::A), faceUp(false) {}

	Card(CardSuit s, CardRank r, bool f)
		: suit(s), rank(r), faceUp(f) {}

	std::string rankString() const {
		switch (rank) {
		case CardRank::A:  return "A";
		case CardRank::R2: return "2";
		case CardRank::R3: return "3";
		case CardRank::R4: return "4";
		case CardRank::R5: return "5";
		case CardRank::R6: return "6";
		case CardRank::R7: return "7";
		case CardRank::R8: return "8";
		case CardRank::R9: return "9";
		case CardRank::R10: return "10";
		case CardRank::J:  return "J";
		case CardRank::Q:  return "Q";
		case CardRank::K:  return "K";
		default: return "";
		}
	}

	std::string colorPrefix() const {
		switch (suit) {
		case CardSuit::HEARTS:
		case CardSuit::DIAMONDS:
			return "red";
		case CardSuit::CLUBS:
		case CardSuit::SPADES:
			return "black";
		default: return "";
		}
	}

	int rankValue() const { return static_cast<int>(rank); }
};
