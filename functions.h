#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"

void clearBuffer(void);

void printMenu(List **board);
void displayBoard(List **board);

void initSample(List **board);

void editListMenu(List *board);
void addItems(List *board);

#endif