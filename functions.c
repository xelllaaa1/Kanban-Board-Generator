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
				displayBoard(*board);
				break;

			case 2:
				// Make user enter the node's name
				printf("\nEnter desired node's name: ");
				char nodeName[MAX];
				clearBuffer();
				fgets(nodeName, sizeof(nodeName), stdin);
				nodeName[strcspn(nodeName, "\n")] = '\0';

				// Find it in the linked list using findNode function.
				List *desiredNode = findNode(*board, nodeName);
				
				// If failed to find, run this menu again.
				if(desiredNode != NULL) editListMenu(desiredNode);
				else printf("Couldn't find node %s\n", nodeName);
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

void displayBoard(List *board)
{
	if (board == NULL) {
		puts("Board is empty.");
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

void editListMenu(List *node)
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
				editItem(node);
				break;

			case 2:
				addItem(node);
				break;

			case 3:
				// delete
				if (node->items != NULL) deleteItem(node);
				else printf("Object %s has no items.");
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

// Function to find the target item.
Item *findItem(List *node, char *targetItem)
{
	Item *currentItem = node->items;
	while(currentItem != NULL)
	{
		if(strcmp(currentItem->name, targetItem) == 0) return currentItem;
		currentItem = currentItem->nextItem;
	}
	return NULL;
}

void editItem(List *node)
{
	printf("Enter the item's name you want to edit: ");
	char targetItemName[MAX];
	clearBuffer();
	fgets(targetItemName, sizeof(targetItemName), stdin);
	targetItemName[strcspn(targetItemName, "\n")] = '\0';
	
	// 1. Find the target item in node's linked list.
	Item *targetItem = findItem(node, targetItemName);
	
	// 2. Change it's name to new name.
	if(targetItem != NULL)
	{
		printf("Enter the new name for this item: ");
		char newName[MAX];
		fgets(newName, sizeof(newName), stdin);
		newName[strcspn(newName, "\n")] = '\0';

		strcpy(targetItem->name, newName);
	}

	else printf("Couldn't find item with name \"%s\" in %s\n", targetItemName, node->name);
	return;
}

void addItem(List *node)
{	
	// 1. If the correct node was found, loop through its items until hit last item
	printf("Enter new item's name: ");
	char newItemName[MAX];
	clearBuffer();
	fgets(newItemName, sizeof(newItemName), stdin);
	newItemName[strcspn(newItemName, "\n")] = '\0';
	
	Item *newItem = malloc(sizeof(Item));
	strcpy(newItem->name, newItemName);
	newItem->nextItem = NULL;
	
	if(node->items == NULL) node->items = newItem;

	else
	{
		Item *currentItem = node->items;
		while(currentItem->nextItem != NULL)
		{
			currentItem = currentItem->nextItem;
		}

		// 3. change that nextItem to point to the new item,
		currentItem->nextItem = newItem;
	}
	printf("Item \"%s\" added successfully.\n", newItem->name);
	return;
}

void deleteItem(List *node)
{
	Item *previousItem = NULL;
	Item *currentItem = node->items;
	
	printf("Enter the name of item to be deleted: ");
	char targetItem[MAX];
	clearBuffer();
	fgets(targetItem, sizeof(targetItem), stdin);
	targetItem[strcspn(targetItem, "\n")] = '\0';
	
	// 1. Loop through it's items to find the correct item, preserving the previous and next item pointers.
	while(currentItem != NULL && strcmp(currentItem->name, targetItem) != 0)
	{
		previousItem = currentItem;
		currentItem = currentItem->nextItem;
	}
	// If the item wasn't found, return with message.
	if(currentItem == NULL)
	{
		printf("Couldn't find item \"%s\" in %s\n", targetItem, node->name);
		return;
	}
	if(previousItem != NULL)
	{
		// 2. When found the correct item, make the previous item point to next item.
		previousItem->nextItem = currentItem->nextItem;
		// 3. Free memory for current item.
		free(currentItem);
	}
	else node->items = currentItem->nextItem;
	printf("Item \"%s\" deleted successfully.\n", targetItem);
	return;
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

		fscanf(stdin, "%d", &choice);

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
			
			default:
				puts("Invalid command\n");
				break;
		}
	}
}

void editNode(List *board)
{
	printf("Enter the name of the list to edit: ");
	char targetNodeName[MAX];
	clearBuffer();
	fgets(targetNodeName, sizeof(targetNodeName), stdin);
	targetNodeName[strcspn(targetNodeName, "\n")] = '\0';

	List *targetNode = findNode(board, targetNodeName);

	if (targetNode == NULL)
	{
		printf("Couldn't find the list \"%s\"\n", targetNodeName);
		return;
	}

	printf("Enter new name for list '%s': ", targetNode->name);
	char newName[MAX];
	fgets(newName, sizeof(newName), stdin);
	newName[strcspn(newName, "\n")] = '\0';

	strcpy(targetNode->name, newName);

	printf("List \"%s\" edited successfully.\n", targetNode->name);
}

void addNode(List **board)
{
	printf("Enter the name of the new list: ");
	char newNodeName[100];
	clearBuffer();
	fgets(newNodeName, sizeof(newNodeName), stdin);
	newNodeName[strcspn(newNodeName, "\n")] = '\0';

	List *newNode = malloc(sizeof(List));

	if(newNode == NULL)
	{
    	puts("Memory allocation failed.");
    	return;
	}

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
	clearBuffer();
	fgets(targetNodeName, sizeof(targetNodeName), stdin);
	targetNodeName[strcspn(targetNodeName, "\n")] = '\0';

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

void saveToFile(List *board)
{
	char fileName[30];
	printf("Enter filename (example.txt): ");
	clearBuffer();
	fgets(fileName, sizeof(fileName), stdin);
	fileName[strcspn(fileName, "\n")] = '\0';
	
	FILE *file = fopen(fileName, "w");
	if(file == NULL)
	{
		puts("Error opening file for writing.");
		return;
	}

	// 1. Iterate over list objects of a linked list board.
	// 2. Print the name of the list object: "Object: %s"
	// 3. Check if that object's items are empty.
	// - If there are no items, move to next node of List linked list.
	// 	 Go to step 1.
	// - If there are items, go to step 4.
	// 4. Iterate over items of a node.
	// 5. Print the name of the item: "Item: %s"
	// 6. Move to next node.
	
	List *currentNode = board;
	Item *currentItem = NULL;

	while(currentNode != NULL)
	{
		fprintf(file, "Object: %s\n", currentNode->name);
		if(currentNode->items == NULL)
		{
			fprintf(file, "No items.\n");
			currentNode = currentNode->nextNode;
		}
		else
		{
			currentItem = currentNode->items;
			while(currentItem != NULL)
			{
				fprintf(file, "Item: %s\n", currentItem->name);
				currentItem = currentItem->nextItem;
			}
			currentNode = currentNode->nextNode;
		}
	}

	fclose(file);
	return;
}