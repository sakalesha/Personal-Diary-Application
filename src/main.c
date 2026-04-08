#include "common.h"
#include "diary.h"
#include "undo.h"
#include "persistence.h"

/* Define global pointers */
DiaryEntry* head = NULL;
Action* undoStack = NULL;

int main() {
    int choice;
    char date[MAX_DATE_LEN];
    char content[MAX_CONTENT_LEN];
    char keyword[50], startDate[MAX_DATE_LEN], endDate[MAX_DATE_LEN];
    char inputPassword[50];

    do {
        printf("Enter password to access the diary: ");
        fgets(inputPassword, sizeof(inputPassword), stdin);
        inputPassword[strcspn(inputPassword, "\n")] = '\0';

        if (strcmp(inputPassword, PASSWORD) != 0) {
            printf("Incorrect password. Please try again.\n");
        }
    } while (strcmp(inputPassword, PASSWORD) != 0);

    printf("Access granted.\n");
    loadDiaryFromFile();
    loadUndoFromFile();

    do {
        printf("\n--- Personal Diary Menu ---\n");
        printf("1. Add Entry\n2. View Entries\n3. Update Entry\n4. Delete Entry\n");
        printf("5. Search by Keyword\n6. Search by Date Range\n7. Sort Entries by Date\n");
        printf("8. Undo Last Action\n9. Exit\n10. Clear All Data\nEnter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Enter date (YYYY-MM-DD): ");
                fgets(date, MAX_DATE_LEN, stdin);
                date[strcspn(date, "\n")] = '\0';
                printf("Enter content: ");
                fgets(content, MAX_CONTENT_LEN, stdin);
                content[strcspn(content, "\n")] = '\0';
                addEntry(date, content, 0); 
                break;
            case 2:
                displayEntries();
                break;
            case 3:
                printf("Enter date to update: ");
                fgets(date, MAX_DATE_LEN, stdin);
                date[strcspn(date, "\n")] = '\0';
                printf("Enter new content: ");
                fgets(content, MAX_CONTENT_LEN, stdin);
                content[strcspn(content, "\n")] = '\0';
                updateEntry(date, content);
                break;
            case 4:
                printf("Enter date to delete: ");
                fgets(date, MAX_DATE_LEN, stdin);
                date[strcspn(date, "\n")] = '\0';
                deleteEntry(date);
                break;
            case 5:
                printf("Enter keyword to search: ");
                fgets(keyword, 50, stdin);
                keyword[strcspn(keyword, "\n")] = '\0';
                searchByKeyword(keyword);
                break;
            case 6:
                printf("Enter start date: ");
                fgets(startDate, MAX_DATE_LEN, stdin);
                startDate[strcspn(startDate, "\n")] = '\0';
                printf("Enter end date: ");
                fgets(endDate, MAX_DATE_LEN, stdin);
                endDate[strcspn(endDate, "\n")] = '\0';
                searchByDateRange(startDate, endDate);
                break;
            case 7:
                sortEntries();
                break;
            case 8:
                undoLastAction();
                break;
            case 9:
                printf("Exiting diary...\n");
                break;
            case 10:
                clearAllData();
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 9);

    /* Free memory before exit */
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

    return 0;
}
