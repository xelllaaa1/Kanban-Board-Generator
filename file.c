#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "functions.h"
#include "types.h"

void loadFromFile(List **board)
{
	char fileName[MAX];
	printf("Enter filename (a .txt file): ");
	readLine(fileName, sizeof(fileName));
	
    // error handling
    if (strlen(fileName) == 0)
    {
        puts("Filename can't be empty.\n");
        return;
    }

    if (!hasTxtExtension(fileName))
    {
        puts("Please enter a filename ending in '.txt'.\n");
        return;
    }

    // opens file
	FILE *file = fopen(fileName, "r");
	if(file == NULL)
	{
		printf("Error opening file %s for reading.\n", fileName);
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

void saveToFile(List *board)
{
	char fileName[MAX];
	printf("Enter filename (a .txt file): ");
	readLine(fileName, sizeof(fileName));
	
    // error handling
    if (strlen(fileName) == 0)
    {
        puts("Filename can't be empty.\n");
        return;
    }

    if(!hasTxtExtension(fileName))
    {
        puts("Please enter a filename ending in '.txt'.\n");
        return;
    }

    // opens file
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
	
    printf("'%s' created successfully.\n\n", fileName);
	fclose(file);
	return;
}