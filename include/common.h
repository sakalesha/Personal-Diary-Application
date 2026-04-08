#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATE_LEN 20
#define MAX_CONTENT_LEN 500
#define PASSWORD "diary123"
#define FILENAME "diary_data.bin"
#define UNDO_FILENAME "undo_history.bin"

typedef struct DiaryEntry {
    char date[MAX_DATE_LEN];
    char content[MAX_CONTENT_LEN];
    struct DiaryEntry* next;
} DiaryEntry;

typedef struct Action {
    char actionType[10];
    DiaryEntry entry;
    struct Action* next;
} Action;

// Global state sharing
extern DiaryEntry* head;
extern Action* undoStack;

#endif /* COMMON_H */
