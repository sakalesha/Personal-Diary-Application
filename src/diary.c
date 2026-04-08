#include "diary.h"

DiaryEntry* createEntry(char date[], char content[]) {
    DiaryEntry* newEntry = (DiaryEntry*)malloc(sizeof(DiaryEntry));
    strcpy(newEntry->date, date);
    strcpy(newEntry->content, content);
    newEntry->next = NULL;
    return newEntry;
}

void addEntry(char date[], char content[], int silent) {
    DiaryEntry* newEntry = createEntry(date, content);
    if (head == NULL) {
        head = newEntry;
    } else {
        DiaryEntry* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newEntry;
    }
    pushUndo("add", *newEntry);
    if (!silent) {
        printf("Entry added successfully.\n");
        saveDiaryToFile();
    }
}

void updateEntry(char date[], char newContent[]) {
    DiaryEntry* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->date, date) == 0) {
            pushUndo("update", *temp);
            strcpy(temp->content, newContent);
            printf("Entry updated successfully.\n");
            saveDiaryToFile();
            return;
        }
        temp = temp->next;
    }
    printf("Entry not found.\n");
}

void deleteEntry(char date[]) {
    DiaryEntry* temp = head;
    DiaryEntry* prev = NULL;

    if (temp != NULL && strcmp(temp->date, date) == 0) {
        head = temp->next;
        pushUndo("delete", *temp);
        free(temp);
        printf("Entry deleted.\n");
        saveDiaryToFile();
        return;
    }

    while (temp != NULL && strcmp(temp->date, date) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Entry not found.\n");
        return;
    }

    prev->next = temp->next;
    pushUndo("delete", *temp);
    free(temp);
    printf("Entry deleted.\n");
    saveDiaryToFile();
}

void displayEntries() {
    if (head == NULL) {
        printf("Diary is empty.\n");
        return;
    }
    DiaryEntry* temp = head;
    printf("\n--- Diary Entries ---\n");
    while (temp != NULL) {
        printf("Date: %s\nContent: %s\n---------------------\n", temp->date, temp->content);
        temp = temp->next;
    }
}

void searchByKeyword(char keyword[]) {
    DiaryEntry* temp = head;
    int found = 0;
    while (temp != NULL) {
        if (strstr(temp->content, keyword)) {
            printf("Date: %s\nContent: %s\n------------------\n", temp->date, temp->content);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) printf("No entries with keyword found.\n");
}

int compareDates(char* d1, char* d2) {
    return strcmp(d1, d2);
}

void searchByDateRange(char* startDate, char* endDate) {
    DiaryEntry* temp = head;
    while (temp != NULL) {
        if (compareDates(temp->date, startDate) >= 0 && compareDates(temp->date, endDate) <= 0) {
            printf("Date: %s\nContent: %s\n------------------\n", temp->date, temp->content);
        }
        temp = temp->next;
    }
}

static DiaryEntry* mergeSorted(DiaryEntry* a, DiaryEntry* b) {
    if (!a) return b;
    if (!b) return a;
    DiaryEntry* result;
    if (compareDates(a->date, b->date) <= 0) {
        result = a;
        result->next = mergeSorted(a->next, b);
    } else {
        result = b;
        result->next = mergeSorted(a, b->next);
    }
    return result;
}

static void splitList(DiaryEntry* source, DiaryEntry** front, DiaryEntry** back) {
    DiaryEntry* fast;
    DiaryEntry* slow = source;
    if (!source || !source->next) {
        *front = source;
        *back = NULL;
        return;
    }
    fast = source->next;
    while (fast) {
        fast = fast->next;
        if (fast) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

static void mergeSort(DiaryEntry** headRef) {
    DiaryEntry* headNode = *headRef;
    DiaryEntry* a;
    DiaryEntry* b;
    if (!headNode || !headNode->next) return;
    splitList(headNode, &a, &b);
    mergeSort(&a);
    mergeSort(&b);
    *headRef = mergeSorted(a, b);
}

void sortEntries() {
    mergeSort(&head);
    printf("Entries sorted by date.\n");
    saveDiaryToFile();
}

void clearAllData() {
    char confirm;
    printf("ARE YOU SURE? This will delete all entries and history permanently. (y/n): ");
    scanf(" %c", &confirm);
    if (confirm == 'y' || confirm == 'Y') {
        while (head != NULL) {
            DiaryEntry* temp = head;
            head = head->next;
            free(temp);
        }
        while (undoStack != NULL) {
            Action* temp = undoStack;
            undoStack = undoStack->next;
            free(temp);
        }
        remove(FILENAME);
        remove(UNDO_FILENAME);
        printf("All data cleared successfully.\n");
    } else {
        printf("Operation cancelled.\n");
    }
}
