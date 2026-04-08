#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "common.h"

void applyCipher(char* data, int len);
void saveDiaryToFile();
void loadDiaryFromFile();
void saveUndoToFile();
void loadUndoFromFile();

#endif /* PERSISTENCE_H */
