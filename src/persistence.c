#include "persistence.h"

void applyCipher(char* data, int len) {
    char* key = PASSWORD;
    int keyLen = strlen(key);
    int i;
    for (i = 0; i < len; i++) {
        data[i] ^= key[i % keyLen];
    }
}

void saveDiaryToFile() {
    FILE* file = fopen(FILENAME, "wb");
    if (!file) {
        printf("Error: Could not open file for saving.\n");
        return;
    }
    DiaryEntry* temp = head;
    while (temp != NULL) {
        /* Encrypt content before writing */
        applyCipher(temp->content, MAX_CONTENT_LEN);
        
        /* Write fixed fragments to avoid pointer issues */
        fwrite(temp->date, sizeof(char), MAX_DATE_LEN, file);
        fwrite(temp->content, sizeof(char), MAX_CONTENT_LEN, file);
        
        /* Decrypt back to keep memory original */
        applyCipher(temp->content, MAX_CONTENT_LEN);
        
        temp = temp->next;
    }
    fclose(file);
}

void loadDiaryFromFile() {
    FILE* file = fopen(FILENAME, "rb");
    char date[MAX_DATE_LEN];
    char content[MAX_CONTENT_LEN];
    if (!file) return; /* No file yet, which is fine for first run */
    while (fread(date, sizeof(char), MAX_DATE_LEN, file) == MAX_DATE_LEN) {
        if (fread(content, sizeof(char), MAX_CONTENT_LEN, file) != MAX_CONTENT_LEN) break;
        
        /* Decrypt content after reading */
        applyCipher(content, MAX_CONTENT_LEN);
        
        /* Rebuild the linked list (bypassing the undo stack for loading) */
        DiaryEntry* newEntry = (DiaryEntry*)malloc(sizeof(DiaryEntry));
        strcpy(newEntry->date, date);
        strcpy(newEntry->content, content);
        newEntry->next = NULL;
        if (head == NULL) {
            head = newEntry;
        } else {
            DiaryEntry* temp = head;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newEntry;
        }
    }
    fclose(file);
}

void saveUndoToFile() {
    FILE* file = fopen(UNDO_FILENAME, "wb");
    if (!file) return;
    Action* temp = undoStack;
    while (temp != NULL) {
        /* Encrypt the snapshot entry content within the action */
        applyCipher(temp->entry.content, MAX_CONTENT_LEN);
        
        fwrite(temp->actionType, sizeof(char), 10, file);
        fwrite(temp->entry.date, sizeof(char), MAX_DATE_LEN, file);
        fwrite(temp->entry.content, sizeof(char), MAX_CONTENT_LEN, file);
        
        /* Decrypt back to keep memory original */
        applyCipher(temp->entry.content, MAX_CONTENT_LEN);
        
        temp = temp->next;
    }
    fclose(file);
}

void loadUndoFromFile() {
    FILE* file = fopen(UNDO_FILENAME, "rb");
    char type[10];
    char date[MAX_DATE_LEN];
    char content[MAX_CONTENT_LEN];
    Action* tempHead = NULL;
    Action* tempTail = NULL;
    if (!file) return;
    while (fread(type, sizeof(char), 10, file) == 10) {
        if (fread(date, sizeof(char), MAX_DATE_LEN, file) != MAX_DATE_LEN) break;
        if (fread(content, sizeof(char), MAX_CONTENT_LEN, file) != MAX_CONTENT_LEN) break;
        applyCipher(content, MAX_CONTENT_LEN);
        Action* newAction = (Action*)malloc(sizeof(Action));
        strcpy(newAction->actionType, type);
        strcpy(newAction->entry.date, date);
        strcpy(newAction->entry.content, content);
        newAction->next = NULL;
        if (tempHead == NULL) {
            tempHead = newAction;
            tempTail = newAction;
        } else {
            tempTail->next = newAction;
            tempTail = newAction;
        }
    }
    undoStack = tempHead;
    fclose(file);
}
