#include <stddef.h>

#ifndef LINKED_LIST_STRUCT_H
#define LINKED_LIST_STRUCT_H

typedef struct Node {
    int data;
    struct Node* next;
} LinkedList;

#endif