#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "functions.h"
#include "types.h"

int main(void)
{
    List *board = NULL;

    initSample(&board);
    printMenu(&board);

    return 0;

}