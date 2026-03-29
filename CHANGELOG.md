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