#ifndef DATA_H
#define DATA_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
  void* data;
  struct Node* next;
} Node;

typedef struct {
  int size;
  Node* head;
} LinkedList;

LinkedList* addList();
void addNode(LinkedList* myList, void* data, size_t elementSize);
void* findInList(LinkedList* myList, void* searchKey, int (*compareFunc)(void*, void*));
void sort(LinkedList* myList, int (*compareFunc)(void*, void*));
void printAll(LinkedList* myList, void (*printFunc)(void*));
void saveToDisc(LinkedList* myList, char* fName, size_t elementSize);
void freeMem(LinkedList* myList);
LinkedList* loadList(char* fName, size_t elementSize);
void printMenu();
bool isEmpty(LinkedList* myList);

#endif