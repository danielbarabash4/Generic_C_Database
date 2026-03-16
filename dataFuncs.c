#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"

void printMenu() {
  printf("[1] - Add new list\n");
  printf("[2] - Add item to the list\n");
  printf("[3] - find item in the list\n");
  printf("[4] - Load list from file\n");
  printf("[5] - Sort list\n");
  printf("[6] - print the list\n");
  printf("[0] - exit\n");
  printf("type in your option: ");
}

LinkedList* addList() {
  LinkedList* myList = (LinkedList*)malloc(sizeof(LinkedList));
  myList->size = 0;
  myList->head = NULL;
  return myList;
}

bool isEmpty(LinkedList* myList) {
  if (myList == NULL || myList->head == NULL) {
    return true;
  }
  return false;
}

void addNode(LinkedList* myList, void* data, size_t elementSize) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  if (newNode == NULL) return;
  newNode->data = malloc(elementSize);

  if (newNode->data == NULL) {
    free(newNode);
    return;
  }
  memcpy(newNode->data, data, elementSize);
  newNode->next = NULL;

  Node** pp = &(myList->head);
  while (*pp != NULL) {
    pp = &((*pp)->next);
  }

  *pp = newNode;
  myList->size++;
}

void* findInList(LinkedList* myList, void* searchKey, int (*compareFunc)(void*, void*)) {
  if (isEmpty(myList)) {
    return NULL;
  }

  Node* currNode = myList->head;
  while (currNode != NULL) {
    if (compareFunc(currNode->data, searchKey) == 0) {
      return currNode->data;
    }
    currNode = currNode->next;
  }
  return NULL;
}

void printAll(LinkedList* myList, void (*printFunc)(void*)) {
  if (isEmpty(myList)) {
    return;
  }

  Node* currNode = myList->head;
  while (currNode != NULL) {
    printFunc(currNode->data);
    currNode = currNode->next;
  }
}

void freeMem(LinkedList* myList) {
  if (isEmpty(myList)) {
    free(myList);
    return;
  }

  Node* currNode = myList->head;
  Node* nextNode;

  while (currNode != NULL) {
    nextNode = currNode->next;
    free(currNode->data);
    free(currNode);
    currNode = nextNode;
  }
  free(myList);
}

void splitList(Node* source, Node** frontRef, Node** backRef) {
  Node* fast;
  Node* slow;

  slow = source;
  fast = source->next;

  while (fast != NULL) {
    fast = fast->next;
    if (fast != NULL) {
      slow = slow->next;
      fast = fast->next;
    }
  }

  *frontRef = source;
  *backRef = slow->next;
  slow->next = NULL;
}

Node* sortedMerge(Node* a, Node* b, int (*compareFunc)(void*, void*)) {
  Node* result = NULL;

  if (a == NULL) return b;
  if (b == NULL) return a;

  if (compareFunc(a->data, b->data) <= 0) {
    result = a;
    result->next = sortedMerge(a->next, b, compareFunc);
  } else {
    result = b;
    result->next = sortedMerge(a, b->next, compareFunc);
  }
  return result;
}

void mergeSort(Node** headRef, int (*compareFunc)(void*, void*)) {
  Node* head = *headRef;
  Node* a;
  Node* b;

  if ((head == NULL) || (head->next == NULL)) {
    return;
  }

  splitList(head, &a, &b);

  mergeSort(&a, compareFunc);
  mergeSort(&b, compareFunc);

  *headRef = sortedMerge(a, b, compareFunc);
}

void sort(LinkedList* myList, int (*compareFunc)(void*, void*)) {
  if (myList == NULL || isEmpty(myList) || myList->size < 2) {
    return;
  }

  mergeSort(&(myList->head), compareFunc);
}

void saveToDisc(LinkedList* myList, char* fName, size_t elementSize) {
  if (isEmpty(myList)) {
    return;
  }

  FILE* pFile = fopen(fName, "wb");

  if (pFile == NULL) {
    printf("Error opening file");
    return;
  }

  Node* item = myList->head;
  while (item != NULL) {
    size_t written = fwrite(item->data, elementSize, 1, pFile);
    if (written != 1) {
      printf("Error writing element to file.\n");
      break;
    }
    item = item->next;
  }

  fclose(pFile);
}

LinkedList* loadList(char* fName, size_t elementSize) {
  FILE* pFile = fopen(fName, "rb");
  if (pFile == NULL) {
    printf("Error opening file");
    return NULL;
  }

  LinkedList* newList = addList();
  if(newList == NULL){
    fclose(pFile);
    printf("Error creating new list");
    return NULL;
  }

  void* buffer = malloc(elementSize);
  if (buffer == NULL) {
    fclose(pFile);
    return newList;
  }

  while (fread(buffer, elementSize, 1, pFile) == 1) {
    addNode(newList, buffer, elementSize);
  }

  free(buffer);
  fclose(pFile);
  return newList;
}