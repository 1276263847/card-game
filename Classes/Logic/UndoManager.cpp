#include "UndoManager.h"

void UndoManager::pushCommand(ICommand* cmd)
{
	_stack.push_back(cmd);
}

bool UndoManager::canUndo() const
{
	return !_stack.empty();
}

void UndoManager::undoLast()
{
	if (_stack.empty()) return;
	ICommand* cmd = _stack.back();
	_stack.pop_back();
	cmd->undo();
}

void UndoManager::clear()
{
	_stack.clear();
}
