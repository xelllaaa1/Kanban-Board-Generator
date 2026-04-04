#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "functions.h"
#include "types.h"

// clears newline character 
void clearBuffer(void)
{
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

// reads newline from fgets
void readLine(char *input, int size)
{
    if (fgets(input, size, stdin) != NULL) // ensures line is actually read
    {
        input[strcspn(input, "\n")] = '\0';
    }
}

// ensure .txt extension is input by user
bool hasTxtExtension(const char *fileName)
{
    int len = strlen(fileName);

    // smallest name is .txt
    if (len < 4)
    {
        return false;
    }

    // return 1 if final 4 indexes are '.txt'
    return strcmp(fileName + len - 4, ".txt") == 0;
}