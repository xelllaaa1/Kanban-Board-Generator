#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

void printMenu(void)
{
	int choice; //user choice

	//menu
	printf("1.Display board\n"
		"2.Load board from a file\n"
		"3.Edit list\n"
		"4.Edit Board\n"
		"5.Save baord to a file\n"
		"6.Quit\n"
		"Enter your choice(1-6): ");
	fflush(stdout);

	//receive choice
	do
	{
		scanf("%d", &choice);

		if(choice < 1 || choice > 6) {
			puts("Please enter a number from 1 to 6.\n");
			fflush(stdout);
		}

	} while(choice < 1 || choice > 6);

	//run function based on choice
	switch (choice) {
		case 1:
			display_board();
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		default:
			//quit
			break;
	}

}

void displayBoard()
{

}
void loadBoard(FILE *file)
{

}