#include <stddef.h>

#ifndef LINKED_LIST_STRUCT_H
#define LINKED_LIST_STRUCT_H
 
typedef enum {
    INT,
    FLOAT,
    DOUBLE,
    CHAR,
    STRING,
    LONG,
    LONG_LONG,
    LONG_LONG_INT,
    LONG_INT,
    LONG_DOUBLE,
    SHORT,
    SHORT_INT,
    UNSIGNED_INT,
    UNSIGNED_LONG,
    UNSIGNED_LONG_LONG,
    UNSIGNED_SHORT,
    UNSIGNED_CHAR,
    UNSIGNED_LONG_INT,
    UNSIGNED_LONG_LONG_INT,
    SIGNED_CHAR,
    NONE,
    BOOL
} DataType;

typedef struct Node {
    void* data;
    DataType type;
    struct Node* next;
} LinkedListType;

#endif