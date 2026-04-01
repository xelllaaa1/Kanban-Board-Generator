#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"
#include "types.h"

int main(void)
{
    // Board's initial address.
    List *board = NULL;

    // Initialise default board and print it.
    initSample(&board);
    printMenu(&board);
    printAscii();

    return 0;
}