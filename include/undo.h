#ifndef UNDO_H
#define UNDO_H

#include "common.h"
#include "persistence.h"

void pushUndo(char* actionType, DiaryEntry entry);
Action* popUndo();
void undoLastAction();

#endif /* UNDO_H */
