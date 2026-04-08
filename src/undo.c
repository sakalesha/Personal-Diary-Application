#include "undo.h"
#include "diary.h"

void pushUndo(char* actionType, DiaryEntry entry) {
    Action* newAction = (Action*)malloc(sizeof(Action));
    strcpy(newAction->actionType, actionType);
    newAction->entry = entry;
    newAction->next = undoStack;
    undoStack = newAction;
    saveUndoToFile();
}

Action* popUndo() {
    if (undoStack == NULL) return NULL;
    Action* temp = undoStack;
    undoStack = undoStack->next;
    saveUndoToFile();
    return temp;
}

void undoLastAction() {
    Action* action = popUndo();
    if (!action) {
        printf("Nothing to undo.\n");
        return;
    }
    if (strcmp(action->actionType, "add") == 0) {
        deleteEntry(action->entry.date);
    } else if (strcmp(action->actionType, "delete") == 0) {
        addEntry(action->entry.date, action->entry.content, 1);
    } else if (strcmp(action->actionType, "update") == 0) {
        updateEntry(action->entry.date, action->entry.content);
    }
    free(action);
    printf("Last action undone.\n");
    saveDiaryToFile();
}
