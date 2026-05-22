#pragma once

#include "Commands/ICommand.h"
#include <vector>

class UndoManager {
public:
	void pushCommand(ICommand* cmd);
	bool canUndo() const;
	void undoLast();
	void clear();

private:
	std::vector<ICommand*> _stack;
};
