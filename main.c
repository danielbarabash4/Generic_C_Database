#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "data.h"

void printInt(void* data) {
  if (data == NULL) return;
  printf("[%d] ", *(int*)data);
}

int compareInt(void* a, void* b) { return (*(int*)a - *(int*)b); }

int main() {
  int choice;
  int value;
  LinkedList* workList = NULL;
  char* fileName = "list.bin";

  do {
    printMenu();
    if (scanf("%d", &choice) != 1) {
      printf("Invalid input.\n");
      while (getchar() != '\n');
      continue;
    }

    switch (choice) {
      case 1:
        if (workList != NULL) {
          freeMem(workList);
        }
        workList = addList();
        printf("New list created.\n");
        break;

      case 2:
        if (workList == NULL) {
          printf("Error: Create a list first.\n");
        } else {
          printf("Enter a number: ");
          scanf("%d", &value);
          addNode(workList, &value, sizeof(int));
        }
        break;

      case 3:
        if (isEmpty(workList)) {
          printf("List is empty.\n");
        } else {
          printf("Search for: ");
          scanf("%d", &value);
          void* found = findInList(workList, &value, compareInt);
          if (found) {
            printf("Found: %d\n", *(int*)found);
          } else {
            printf("Not found.\n");
          }
        }
        break;

      case 4:
        if (workList != NULL) freeMem(workList);
        workList = loadList(fileName, sizeof(int));
        printf("Loaded.\n");
        break;

      case 5:
        if (!isEmpty(workList)) {
          sort(workList, compareInt);
          printf("Sorted.\n");
        }
        break;

      case 6:
        if (isEmpty(workList)) {
          printf("Empty.\n");
        } else {
          printAll(workList, printInt);
          printf("\n");
        }
        break;

      case 7:
        saveToDisc(workList, fileName, sizeof(int));
        printf("Saved.\n");
        break;

      case 0:
        if (workList != NULL) freeMem(workList);
        printf("good bye!\n");
        break;

      default:
        printf("Invalid option.\n");
        break;
    }
  } while (choice != 0);

  return 0;
}