#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "functions.h"
#include "types.h"

void displayBoard(List *board)
{
	if (board == NULL) {
		puts("\nBoard is empty.");
		return;
	}

	List *currentList = board;
	
	puts("");
	while (currentList != NULL) 
	{
		printf("%s\n", currentList->name);

		Item *currentItem = currentList->items;

		if (currentItem == NULL) {
			printf("  No items.\n");
		}

		while (currentItem != NULL) 
		{
			printf("  %s\n", currentItem->name);
			currentItem = currentItem->nextItem;
		}

		currentList = currentList->nextNode;
		puts("");
	}
}

void editBoardMenu(List **board)
{
	int choice = 0;

	while (choice != 4)
	{
		printf("\n1. Edit the name of a list\n"
			"2. Add a new list\n"
			"3. Delete a list\n" 
			"4. Return to the main menu\n"
			"Enter your choice(1-4): ");

        if (fscanf(stdin, "%d", &choice) != 1)
        {
            puts("Please enter a number from 1 to 4.");
			clearBuffer();
            continue;
        }

        clearBuffer();

		if (choice < 1 || choice > 4)
		{
			puts("Please enter a number from 1 to 4.");
			continue;
		}

		switch (choice)
		{
			
			case 1:
				// Rename existing list on the board
				editNode(*board);
				break;
			
			case 2:
				// Add a new list into the board
				addNode(board);
				break;
			
			case 3:
				// Delete a list from the board and free its memory
				deleteNode(board);
				break;
			
			case 4:
				break;
		}
	}
}

// Function to find the target node.
List *findNode(List *board, char *targetNode)
{
	List *currentNode = board;
	while(currentNode != NULL)
	{
		if (strcmp(currentNode->name, targetNode) == 0) return currentNode;
		currentNode = currentNode->nextNode;
	}
	return NULL;
}

void addNode(List **board)
{
	printf("Enter the name of the new list: ");
	char newNodeName[100];
    readLine(newNodeName, sizeof(newNodeName));

	List *newNode = malloc(sizeof(List));

	if(newNode == NULL)
	{
    	puts("Memory allocation failed.");
    	return;
	}

	// assign new list with name, no items, and insert at beginning of linked list
	strcpy(newNode->name, newNodeName);
	newNode->items = NULL;
	newNode->nextNode = *board;
	*board = newNode;

	printf("List \"%s\" added successfully.\n", newNode->name);
}

void deleteNode(List **board)
{
	printf("Enter the name of the list to delete: ");
	char targetNodeName[MAX];
	readLine(targetNodeName, sizeof(targetNodeName));

	List *currNode = *board;
	List *prevNode = NULL;

	// Search for target list while still tracking the previous node too
	while (currNode != NULL && strcmp(currNode->name, targetNodeName) != 0)
	{
		prevNode = currNode;
		currNode = currNode->nextNode;
	}

	// List not found
	if (currNode == NULL)
	{
		printf("Couldn't find list \"%s\"\n", targetNodeName);
		return;
	}

	// If deleting first node, move the board head forward
	if (prevNode == NULL) *board = currNode->nextNode;
	else prevNode->nextNode = currNode->nextNode;

	// Freeing items before freeing list node
	Item *currItem = currNode->items; 

	while (currItem != NULL)
	{
		Item *temp = currItem;
		currItem = currItem->nextItem;
		free(temp);
	}

	free(currNode);
	printf("List \"%s\" deleted successfully.\n", targetNodeName);
}

void editNode(List *board)
{
	printf("Enter the name of the list to edit: ");
	char targetNodeName[MAX];
	readLine(targetNodeName, sizeof(targetNodeName));

	List *targetNode = findNode(board, targetNodeName);

	if (targetNode == NULL)
	{
		printf("Couldn't find the list \"%s\"\n", targetNodeName);
		return;
	}

	printf("Enter new name for list '%s': ", targetNode->name);
	char newName[MAX];
	readLine(newName, sizeof(newName));

	// assigns new name
	strcpy(targetNode->name, newName);

	printf("List \"%s\" edited successfully.\n", targetNode->name);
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

	// Make the initial board pointer the first object.
	*board = object1;
}