#include "BoardLogic.h"
#include "View/CardSprite.h"
#include <algorithm>

USING_NS_CC;

void BoardLogic::initColumns(int numCols)
{
	for (int i = 0; i < numCols; ++i) {
		_columns[i].clear();
	}
}

void BoardLogic::addCard(int col, CardSprite* card)
{
	if (col < 0 || col >= 3) return;
	_columns[col].push_back(card);
}

void BoardLogic::removeCard(int col, CardSprite* card)
{
	if (col < 0 || col >= 3) return;
	auto& vec = _columns[col];
	vec.erase(std::remove(vec.begin(), vec.end(), card), vec.end());
}

CardSprite* BoardLogic::getTopCard(int col) const
{
	if (col < 0 || col >= 3 || _columns[col].empty()) return nullptr;
	return _columns[col].back();
}

int BoardLogic::findColumn(CardSprite* card) const
{
	for (int col = 0; col < 3; ++col) {
		for (auto c : _columns[col]) {
			if (c == card) return col;
		}
	}
	return -1;
}

bool BoardLogic::isColumnEmpty(int col) const
{
	if (col < 0 || col >= 3) return true;
	return _columns[col].empty();
}

const std::vector<CardSprite*>& BoardLogic::getColumn(int col) const
{
	return _columns[col];
}
