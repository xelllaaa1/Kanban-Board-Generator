# CHANGELOG.md

## Version 0.1
1. Some changes, I don't remember as of now.

# Version 0.2
There are quite a few changes in this version, despite everything taking less than an hour.

### `main.c`
1. Moved struct definitions to new `types.h` file.
2. Added a new function call to `initSample()` function.
3. Changed `board` linked list declaration in accordance to new type definition.
4. Made `main.c` include new `types.h`.

### `functions.c`
1. Changed function parameters to take in a pointer to a pointer to `board`, in order to be able to change the address it is pointing to in the future.
2. Added a newline between menu and board printing for readability.
3. Coded a new function `initSample()` to initialise a test kanban board for testing of future program functionality.
It takes the address of the first node of the linked list as a parameter (which is initially NULL as it is passed from main) and initialises 4 nodes with several item objects in each node.
It then returns the new address of the first node as the starting address of the linked list via pass-by-reference.
4. Made `functions.c` include new `types.h`.

### `functions.h`
1. Removed comments from last push.
2. Added new `initSample()` function prototype.

### `types.h`
1. Moved `struct` `list` and `item` definitions from `main.c`.
2. Added `typedef` keywords to structs for readability and saving typing time.

## Version 0.3
A massive pack of changes.

### `functions.c`
1. Added new `clearBuffer()` function. It clears the program's buffer from redundant newlines which break its workflow.
2. Slightly fixed `printMenu()` function's output format to be consistent.
3. Added `editListMenu()` function call to `printMenu()`. Works the same as the parent `printMenu()`.
4. Added `editListMenu()` function implementation.
5. Added `addItem()` function. It lets the user add new items to existing list objects.

### `functions.h`
1. Added `editListMenu` and `addItem()` function prototypes.

## Version 0.4
More changes.

### `main.c`
1. `printMenu(*board)` to `printMenu(board)`.

### `functions.c`
1. Removed `stdbool.h` header.
2. Made `editListMenu()` be friends with `printMenu()`.
3. `printMenu()` and `displayBoard()` functions now don't need pointer to pointer to the start of the board.
4. Changed the order in which the menu options went in `printMenu()`.
4. Changed formatting slightly for `printMenu()`.
5. `editListMenu()` now supports editing/deleting items of a certain linked list object.
6. Added a new helper function `findNode()`. It takes a pointer to the first element of a linked list and returns a pointer to the target node passed in as an argument.
7. Added a new helper function `findItem()`. It is identical to `findNode()`, but for item nodes.
8. Added `editItem()` and `deleteItem()` function implementations. It is pretty self-explanatory what they do.

### `functions.h`
1. Added function prototypes for `findNote()`, `findItem()`, `editItem()`, `deleteItem()`.
2. Slightly changed function prototypes for `printMenu()`, `displayBoard()`. They no longer require a pointer to a pointer `board`.

## Version 0.4b
Fix.

### `functions.c`
1. Fixed a bug, where program would cause undefined behaviour when trying to add items to nodes with no items because of NULL pointer dereferencing.

## Version 0.5

Board editing functionality added.

### `main.c`
1. Changed `printMenu(board)` to `printMenu(&board)`, so that the board editing function can modify the head of the linked list.

### `functions.c`
1. Changed `printMenu()` to take a pointer to a pointer to `board`. 
2. Case 3 in `printMenu` now takes `editBoardMenu` ; functionality added.
3. Added `editBoardMenu()` function to allowing deletion, edits, and addition of lists into/on the board.
4. Added `editNode()` function to rename an existing list on the board.
5. Added `addNode()` function to create and insert a new list into the board.
6. Added `deleteNode()` function to remove a list from the board and free its memory.

### `functions.h`
1. Changed `printMenu()` function prototype to take a pointer to a pointer to board.
2. Added function prototypes for `editBoardMenu()`, `editNode()`, `addNode()` and `deleteNode()`.

## Version 0.6

### `functions.h`
1. Added `saveToFile()` function prototype.
2. Introduced a macro called `MAX`.

### `functions.c`
1. Added `saveToFile()` function implementation.
It prompts the user to enter the file name they wish to save their board to and save the current board contents in the following format:
Object: Object name
Item: Object item 1
Item: Object item n...
2. Changed all hard-coded char array lengths to macro `MAX`.

## Version 0.7

### `main.c`
1. Added some comments.
2. Added call to `printAscii()` function.

### `functions.h`
1. Added `saveToFile()` and `loadFromFile()` function prototypes.

### `functions.c`
1. Added `saveToFile()` and `loadFromFile()` function implementations. They do exactly what's in their names. See comments for these functions in the source file for details.

## Version 0.7b
Some minor changes to CHANGELOG.md