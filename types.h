#ifndef TYPES_H
#define TYPES_H
#define MAX 30

typedef struct item {
    char name[100];
    struct item *nextItem;
} Item;

typedef struct list {
    char name[100];
    Item *items;
    struct list *nextNode;
} List;

#endif