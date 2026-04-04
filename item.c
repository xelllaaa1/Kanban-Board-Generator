#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "functions.h"
#include "types.h"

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
	
        // errpr handling
		if (fscanf(stdin, "%d", &choice) != 1)
		{
            puts("Please enter a number from 1 to 4.");
			clearBuffer();
            continue;
        }
        
        clearBuffer();

        if(choice < 1 || choice > 4)
		{
			puts("Please enter a number from 1 to 4.");
			continue;
		}

        // user choice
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
				else printf("Object %s has no items.\n", node);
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

void addItem(List *node)
{	
	// 1. If the correct node was found, loop through its items until hit last item
	printf("Enter new item's name: ");
	char newItemName[MAX];
	readLine(newItemName, sizeof(newItemName));
	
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
    readLine(targetItem, sizeof(targetItem));
	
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

void editItem(List *node)
{
	printf("Enter the item's name you want to edit: ");
	char targetItemName[MAX];
	readLine(targetItemName, sizeof(targetItemName));
	
	// 1. Find the target item in node's linked list.
	Item *targetItem = findItem(node, targetItemName);
	
	// 2. Change it's name to new name.
	if(targetItem != NULL)
	{
		printf("Enter the new name for this item: ");
		char newName[MAX];
		readLine(newName, sizeof(newName));

		strcpy(targetItem->name, newName);
	}

	else printf("Couldn't find item with name \"%s\" in %s\n", targetItemName, node->name);
	return;
}