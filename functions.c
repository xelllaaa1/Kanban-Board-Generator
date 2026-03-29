#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

void clearBuffer(void)
{
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

void printMenu(List **board)
{
	int choice = 0; //user choice

	//menu
	while (choice != 6)
	{
		printf("1. Display board\n"
			"2. Edit list\n" // Edit items of a list object
			"3. Edit board\n" // Edit objects of a board
			"4. Save board to a file\n"
			"5. Load board from a file\n"
			"6. Quit program\n"
			"Enter your choice(1-6): ");

		fscanf(stdin, "%d", &choice);

		if(choice < 1 || choice > 6) 
		{
			puts("Please enter a number from 1 to 6.\n");
			continue;
		}

		//follow user command
		switch (choice) {
			case 1:
			//display the board
			displayBoard(board);
			break;

			case 2:
			editListMenu(*board);
			//edit list
			break;

			case 3:
			//edit board
			break;
			case 4:
			//save board to a file
			break;
			case 5:
			//load board from a file
				break;
			case 6:
				//quit
				break;
			default:
				//invalid command
				puts("Invalid command.\n");
				break;
		}

		printf("\n");
	}
}

void displayBoard(List **board)
{
	if (*board == NULL) {
		puts("Board is empty.");
		return;
	}

	List *currentList = *board;

	puts("");
	while (currentList != NULL) 
	{
		printf("%s\n", currentList->name);

		Item *currentItem = currentList->items;

		if (currentItem == NULL) {
			printf("No items.\n");
		}

		while (currentItem != NULL) 
		{
			printf(" %s\n", currentItem->name);
			currentItem = currentItem->nextItem;
		}

		currentList = currentList->nextNode;
	}
}

void initSample(List **board)
{
	//Abey
	List* object1 = malloc(sizeof(List));
	strcpy(object1->name, "Abey");
	object1->nextNode = NULL;
	
	Item *item1_1 = malloc(sizeof(Item));
	strcpy(item1_1->name, "Oculus Pro");
	Item* item1_2 = malloc(sizeof(Item));
	strcpy(item1_2->name, "Oculus Quest 1");
	
	object1->items = item1_1;
	item1_1->nextItem = item1_2;
	item1_2->nextItem = NULL;
	
	// Dante
	List* object2 = malloc(sizeof(List));
	strcpy(object2->name, "Dante");
	object2->nextNode = NULL;
	
	Item *item2_1 = malloc(sizeof(Item));
	strcpy(item2_1->name, "Oculus Quest 1");
	Item *item2_2 = malloc(sizeof(Item));
	strcpy(item2_2->name, "3070 RTX");
	
	object2->items = item2_1;
	item2_1->nextItem = item2_2;
	item2_2->nextItem = NULL;
	
	// Tim
	List *object3 = malloc(sizeof(List));
	strcpy(object3->name, "Tim");
	object3->nextNode = NULL;
	
	Item *item3_1 = malloc(sizeof(Item));
	strcpy(item3_1->name, "Oculus Quest 2");

	object3->items = item3_1;
	item3_1->nextItem = NULL;
	
	// Nick
	List *object4 = malloc(sizeof(List));
	strcpy(object4->name, "Nick");
	object4->nextNode = NULL;
	
	Item *item4_1 = malloc(sizeof(Item));
	strcpy(item4_1->name, "3070 RTX");
	
	object4->items = item4_1;
	item4_1->nextItem = NULL;
	
	object1->nextNode = object2;
	object2->nextNode = object3;
	object3->nextNode = object4;

	*board = object1;
}

void editListMenu(List *board)
{
	int choice = 0;

	while(choice != 4)
	{
		printf("\n1. Edit an item\n"
			"2. Add a new item\n"
			"3. Delete an item\n"
			"4. Return to main menu\n");
		printf("Enter your option: ");
	
		fscanf(stdin, "%d", &choice);
		if(choice < 1 || choice > 4)
		{
			puts("Invalid choice");
			continue;
		}
		switch(choice)
		{
			case 1:
			// edit
			break;

			case 2:
			addItems(board);
			break;

			case 3:
			// delete
			break;

			case 4:
			break;

			default:
			printf("Invalid option: %d", choice);
		}
	}

	puts("");
	return;
}

void addItems(List *board)
{
	List *currentNode = board;

	printf("\nEnter desired node's name: ");
	char nodeName[16];
	clearBuffer();
	fgets(nodeName, sizeof(nodeName), stdin);
	nodeName[strcspn(nodeName, "\n")] = '\0';

	// 1. Loop through nodes to find needed nodeName
	// Find the correct node
	while(strcmp(currentNode->name, nodeName) != 0 && currentNode->nextNode != NULL)
	{
		currentNode = currentNode->nextNode;
	}
	
	// 1b. If correct node wasn't found, return
	if(strcmp(currentNode->name, nodeName) != 0)
	{
		printf("Couldn't find node %s.", nodeName);
		return;
	}
	
	// 2. If the correct node was found, loop through its items until hit last item
	printf("Enter new item's name: ");
	char newItemName[16];
	fgets(newItemName, sizeof(newItemName), stdin);
	newItemName[strcspn(newItemName, "\n")] = '\0';
	
	Item *newItem = malloc(sizeof(Item));
	strcpy(newItem->name, newItemName);
	newItem->nextItem = NULL;
	
	Item *currentItem = currentNode->items;
	while(currentItem->nextItem != NULL)
	{
		currentItem = currentItem->nextItem;
	}

	// 3. change that nextItem to point to the new item,
	currentItem->nextItem = newItem;
	return;
}