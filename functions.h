#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "types.h"

// Useful helpers
void initSample(List **board);
void clearBuffer(void);
void readLine(char *input, int size);
bool hasTxtExtension(const char *fileName);
List *findNode(List *board, char *targetNode);
Item *findItem(List *node, char *targetItem);

// Menus
void printMenu(List **board);
void displayBoard(List *board);
void editListMenu(List *board);
void editBoardMenu(List **board);

// Edit list functions
void addItem(List *node);
void deleteItem(List *node);
void editItem(List *node);

// Edit board functions
void editNode(List *board);
void addNode(List **board);
void deleteNode(List **board);

// File management
void saveToFile(List *board);
void loadFromFile(List **board);

// Ascii art printing
void printAscii(void);

#endif