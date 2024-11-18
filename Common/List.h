#ifndef LIST_H
#define LIST_H

#include <stddef.h>
#include <stdbool.h>

// Node structure
typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

// List structure
typedef struct List {
    Node* head;
    Node* tail;
    size_t size;
} List;

// Function prototypes
void initialize_list(List* list);
void push_front(List* list, int value);
void push_back(List* list, int value);
void pop_front(List* list);
void pop_back(List* list);
int front(const List* list);
int back(const List* list);
bool is_empty(const List* list);
size_t get_size(const List* list);
void display(const List* list);
void clear_list(List* list);

#endif // LIST_H
