#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "functions.h"
#include "types.h"

void printMenu(List **board)
{
	int choice = 0; //user choice

	//menu
	do 
	{
		printf("1. Display board\n"
			"2. Edit list\n"
			"3. Edit board\n"
			"4. Save board to a file\n"
			"5. Load board from a file\n"
			"6. Quit program\n"
			"Enter your choice(1-6): ");

		// error handling
        if (fscanf(stdin, "%d", &choice) != 1)
        {
            puts("Please enter a number from 1 to 6.\n");
			clearBuffer();
            continue;
        }

        clearBuffer();

        if (choice < 1 || choice > 6)
        {
            puts("Please enter a number from 1 to 6.\n");
            continue;
        }

		//follow user command
		switch (choice) {
			case 1:
				//display the board
				displayBoard(*board);
				break;

			case 2:
				// Make user enter the node's name
				printf("\nEnter desired node's name: ");
				char nodeName[MAX];
				readLine(nodeName, sizeof(nodeName));
				nodeName[strcspn(nodeName, "\n")] = '\0';

				// Find it in the linked list using findNode function.
				List *desiredNode = findNode(*board, nodeName);
				
				// If failed to find, run this menu again.
				if(desiredNode != NULL) editListMenu(desiredNode);
				else printf("Couldn't find node \"%s\"\n", nodeName);
				//edit list
				break;

			case 3:
				//edit board
				editBoardMenu(board);
				break;

			case 4:
				//save board to a file
				saveToFile(*board);
				break;
			
				case 5:
				//load board from a file
				loadFromFile(board);
				break;
				
			case 6:
				//quit
				break;
			
			default:
				//invalid command
				puts("\nInvalid command.\n\n");
				break;
		}

		printf("\n");

	} while (choice != 6);
}

void printAscii(void)
{
    FILE *file;
    file = fopen("ascii.txt", "r");
    if(file == NULL)
    {
        puts("Error opening file.");
        return;
    }

    puts("");
    char line[200];
    
    while(fgets(line, 199, file))
    {
        printf("%s", line);
    }

    fclose(file);
}