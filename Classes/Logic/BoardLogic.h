#pragma once

#include "Data/Card.h"
#include <vector>

class CardSprite;

class BoardLogic {
public:
	void initColumns(int numCols = 3);
	void addCard(int col, CardSprite* card);
	void removeCard(int col, CardSprite* card);
	CardSprite* getTopCard(int col) const;
	int  findColumn(CardSprite* card) const;
	bool isColumnEmpty(int col) const;
	const std::vector<CardSprite*>& getColumn(int col) const;

private:
	std::vector<CardSprite*> _columns[3];
};
