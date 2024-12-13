#ifndef LIST_H
#define LIST_H

#include <stddef.h>
#include <stdbool.h>

// Node structure for the generic list
typedef struct ListNode {
    void* data;
    struct ListNode* next;
    struct ListNode* prev;
} ListNode;

// List structure
typedef struct List {
    ListNode* head;
    ListNode* tail;
    size_t data_size;  // Size of the data stored in each node
    size_t size;       // Number of elements in the list
} List;

// Function prototypes
void initialize_list(List* list, size_t data_size);
void push_front(List* list, void* data);
void push_back(List* list, void* data);
void pop_front(List* list);
void pop_back(List* list);
void* front(const List* list);
void* back(const List* list);
bool is_empty(const List* list);
size_t get_size(const List* list);
void display_list(const List* list, void (*print_func)(void*));
void clear_list(List* list);
void remove_data(List* list, void* data, bool (*compare_func)(void*, void*));
bool contains_data(List* list, void* data, bool (*compare_func)(void*, void*));
void push_front_by_pointer(List* list, void* data);

#endif // LIST_H
