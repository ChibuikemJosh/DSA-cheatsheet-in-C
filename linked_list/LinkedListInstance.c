#include "linked_list_struct.h"
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

typedef struct LinkedListClass {
    LinkedListType* (*create)(void);
    LinkedListType* (*createNode)(const void* data_ptr, DataType type);
    LinkedListType* (*fromArray)(const void* arr, DataType type, int size);
} LinkedList;

LinkedListType* create(void) {
    LinkedListType* list = (LinkedListType*)malloc(sizeof(LinkedListType));
    if (!list) return NULL; // Safety check
    list->type = NONE;
    list->next = NULL;
    return list;
}

size_t get_data_size(DataType type) {
    switch (type) {
        case INT: return sizeof(int);
        case FLOAT: return sizeof(float);
        case DOUBLE: return sizeof(double);
        case CHAR: return sizeof(char);
        case STRING: return sizeof(char*); // Pointer size for string
        case LONG: return sizeof(long);
        case LONG_LONG: return sizeof(long long);
        case LONG_LONG_INT: return sizeof(long long int);
        case LONG_INT: return sizeof(long int);
        case LONG_DOUBLE: return sizeof(long double);
        case SHORT: return sizeof(short);
        case SHORT_INT: return sizeof(short int);
        case UNSIGNED_INT: return sizeof(unsigned int);
        case UNSIGNED_LONG: return sizeof(unsigned long);
        case UNSIGNED_LONG_LONG: return sizeof(unsigned long long);
        case UNSIGNED_SHORT: return sizeof(unsigned short);
        case UNSIGNED_CHAR: return sizeof(unsigned char);
        case UNSIGNED_LONG_INT: return sizeof(unsigned long int);
        case UNSIGNED_LONG_LONG_INT: return sizeof(unsigned long long int);
        case SIGNED_CHAR: return sizeof(signed char);
        case BOOL: return sizeof(_Bool);
        case NONE: return 0;
        default: return 0; 
    }
}

LinkedListType* createNode(const void* data_ptr, DataType type) {
    LinkedListType* node = (LinkedListType*)malloc(sizeof(LinkedListType));
    if (!node) return NULL;

    size_t data_size;
    if (type == STRING) {
        data_size = strlen(*(const char**)data_ptr) + 1; 
    } else {
        data_size = get_data_size(type);
    }
    
    if (data_size <= 0) {
        free(node);
        return NULL;
    }

    node->data = malloc(data_size);
    if (!node->data) {
        free(node);
        return NULL;
    }

    node->type = type;

    if (type == STRING) {
        strcpy((char*)node->data, *(const char**)data_ptr);
    }
    
    else {
        memcpy(node->data, data_ptr, data_size);
    }

    node->next = NULL;
    return node;
}

LinkedListType* fromArray(const void* arr, DataType type, int size) {
    if (size <= 0 || !arr) return NULL;
    size_t element_size = get_data_size(type);
    if (element_size == 0 && type != STRING) return NULL;

    // Get a byte pointer to easily perform address arithmetic
    const char* byte_arr = (const char*)arr;

    // Create the head node using the first element
    LinkedListType* head = (type == STRING) ? createNode(&((const char**)arr)[0], type) : createNode(byte_arr, type);
    if (!head) return NULL;

    LinkedListType* current = head;

    for (size_t i = 1; i < size; i++) {
        const void* element_ptr = (type == STRING) ? (const void*)&((const char**)arr)[i] : (const void*)(byte_arr + (i * element_size));

        LinkedListType* new_node = createNode(element_ptr, type);
        if (!new_node) return head;

        new_node->next = NULL;

        current->next = new_node;
        current = new_node;
    }

    return head;
}

LinkedListType* next(LinkedListType *node) {
    if (node == NULL || node->next == NULL)
        return NULL;

    LinkedListType *next_node = node->next;
    return next_node;
}

LinkedListType* append(LinkedListType *list, LinkedListType *node) {
    if (list == NULL || node == NULL)
        return list;

    LinkedListType *current = list;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = node;
    return list;
}

LinkedListType* prepend(LinkedListType *list, LinkedListType *node) {
    if (node == NULL)
        return list;

    node->next = list;
    return node;
}

LinkedListType* remove(LinkedListType *list, LinkedListType *node) {
    if (list == NULL || node == NULL)
        return list;

    if (list == node) {
        LinkedListType *new_head = list->next;
        free(list->data);
        free(list);
        return new_head;
    }

    LinkedListType *current = list;
    while (current->next != NULL && current->next != node) {
        current = current->next;
    }

    if (current->next == node) {
        current->next = node->next;
        free(node->data);
        free(node);
    }

    return list;
}

LinkedListType* clear(LinkedListType *list) {
    LinkedListType *current = list;
    while (current != NULL) {
        LinkedListType *next_node = current->next;
        free(current->data);
        free(current);
        current = next_node;
    }
    return NULL;
}

LinkedListType* copy(LinkedListType *list) {
    if (list == NULL)
        return NULL;

    LinkedListType *new_list = createNode(list->data, list->type);
    if (!new_list)
        return NULL;

    LinkedListType *current_src = list->next;
    LinkedListType *current_dest = new_list;

    while (current_src != NULL) {
        LinkedListType *new_node = createNode(current_src->data, current_src->type);
        if (!new_node) {
            clear(new_list);
            return NULL;
        }
        current_dest->next = new_node;
        current_dest = new_node;
        current_src = current_src->next;
    }

    return new_list;
}

int count(LinkedListType *list, void *data_ptr, DataType type) {
    if (list == NULL || data_ptr == NULL)
        return 0;

    int count = 0;
    LinkedListType *current = list;

    while (current != NULL) {
        if (current->type == type) {
            if (type == STRING) {
                if (strcmp((const char*)current->data, *(const char**)data_ptr) == 0) {
                    count++;
                }
            } else {
                size_t data_size = get_data_size(type);
                if (memcmp(current->data, data_ptr, data_size) == 0) {
                    count++;
                }
            }
        }
        current = current->next;
    }

    return count;
}

