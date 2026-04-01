#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "functions.h"
#include "types.h"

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
			"2. Edit list\n"
			"3. Edit board\n"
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
				else printf("Couldn't find node \"%s\"\n.", nodeName);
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
				puts("Invalid command.\n");
				break;
		}
		printf("\n");
	}
}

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
				editItem(node); // edit an item
				break;

			case 2:
				addItem(node); // add an item
				break;

			case 3:
				// delete an item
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
	char fileName[MAX];
	printf("Enter filename (a .txt file): ");
	clearBuffer();
	fgets(fileName, sizeof(fileName), stdin);
	fileName[strcspn(fileName, "\n")] = '\0';
	
	FILE *file = fopen(fileName, "w");
	if(file == NULL)
	{
		printf("Error opening file %s for writing.", fileName);
		return;
	}

	List *currentNode = board;
	Item *currentItem = NULL;
	
	// 1. Iterate over list objects of a linked list board.
	while(currentNode != NULL)
	{
		// 2. Print the name of the list object: "Object: %s"
		fprintf(file, "Object: %s\n", currentNode->name);
		
		// 3. Check if that object's items are empty.
		// - If there are no items, move to next node of List linked list.
		if(currentNode->items == NULL)
		{
			fprintf(file, "No items.\n");
			currentNode = currentNode->nextNode;
		}
		
		else
		{
			// 4. Iterate over items of a node.
			currentItem = currentNode->items;
			while(currentItem != NULL)
			{
				// 5. Print the name of the item: "Item: %s"
				fprintf(file, "Item: %s\n", currentItem->name);
				currentItem = currentItem->nextItem;
			}
			// 6. Move to next node.
			currentNode = currentNode->nextNode;
		}
	}
	
	fclose(file);
	return;
}

void loadFromFile(List **board)
{
	char fileName[MAX];
	printf("Enter filename (a .txt file): ");
	clearBuffer();
	fgets(fileName, sizeof(fileName), stdin);
	fileName[strcspn(fileName, "\n")] = '\0';
	
	FILE *file = fopen(fileName, "r");
	if(file == NULL)
	{
		printf("Error opening file %s for reading.", fileName);
		return;
	}
	
	// Bool flags to determine where a list/item should go.
	bool isFirstNode = true;
	bool isFirstItem = true;
	char line[MAX];
	
	List *currentNode = NULL;
	List *lastNode = NULL;
	
	Item *currentItem = NULL;
	Item *lastItem = NULL;
	
	// 1. Read file line by line.
	// 2. Read the line into a buffer.
	while(fgets(line, sizeof(line), file) != NULL)
	{
		line[strcspn(line, "\n")] = '\0';
		
		// 3. Depending on what the prefix is, execute a different if statement code.
		// Prefix = "Object: ":
		if(line[0] == 'O')
		{
			isFirstItem = true;
			
			// - Allocate space for this list object.
			currentNode = malloc(sizeof(List));
			
			// 4. Process this line by removing the prefix "Object" or "Item"
			char *nodeName = line + 8;

			// - Initialise it with object name, items pointer null, next node null
			strcpy(currentNode->name, nodeName);
			currentNode->items = NULL;
			currentNode->nextNode = NULL;
			
			// If it's the first list on the board, *board now points to it
			if(isFirstNode)
			{
				*board = currentNode;
				isFirstNode = false;
			}
			// Otherwise, make the previous node's pointer to next node point to
			// the current node.
			else
			{
				lastNode->nextNode = currentNode;
			}
			// Update lastNode to link the next node to it.
			lastNode = currentNode;
		}
		
		// Prefix = "Item: "
		// Follow's the same structure.
		else if(line[0] == 'I')
		{
			currentItem = malloc(sizeof(Item));
			
			char *itemName = line + 6;
			strcpy(currentItem->name, itemName);
			currentItem->nextItem = NULL;
			
			if(isFirstItem)
			{
				currentNode->items = currentItem;
				isFirstItem = false;
			}
			else
			{
				lastItem->nextItem = currentItem;
			}
			lastItem = currentItem;	
		}
	}
	
	fclose(file);
	return;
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