#ifndef TYPES_H
#define TYPES_H
#define MAX 30

typedef struct item {
    char name[MAX];
    struct item *nextItem;
} Item;

typedef struct list {
    char name[MAX];
    Item *items;
    struct list *nextNode;
} List;

#endif