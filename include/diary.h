#ifndef DIARY_H
#define DIARY_H

#include "common.h"
#include "persistence.h"
#include "undo.h"

DiaryEntry* createEntry(char date[], char content[]);
void addEntry(char date[], char content[], int silent);
void updateEntry(char date[], char newContent[]);
void deleteEntry(char date[]);
void displayEntries();
void searchByKeyword(char keyword[]);
int compareDates(char* d1, char* d2);
void searchByDateRange(char* startDate, char* endDate);
void sortEntries();
void clearAllData();

#endif /* DIARY_H */
