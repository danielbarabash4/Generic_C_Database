#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"


int main(){
  int choise;

  do{
    printMenu();
    scanf(" %d",&choise);
    switch (choise)
    {
    case 1:
      printf("1");
      break;
    case 2:
      printf("2");
      break;
    case 3:
      printf("3");
      break;
    case 4:
      printf("4");
      break;
    case 5:
      printf("5");
      break;
    case 0:
      printf("good bye!\n");
      break;
    default:
      printf("Choose a valid option please");
      break;
    }
  } while(choise != 0);

  return 0;
}

void printMenu(){
  printf("[1] - Load list from file\n");
  printf("[2] - Add new list\n");
  printf("[3] - Add item to the list\n");
  printf("[4] - find item in the list\n");
  printf("[5] - Sort list\n");
  printf("[6] - print the list\n");
  printf("[0] - exit\n");
  printf("type in your option: ");
}