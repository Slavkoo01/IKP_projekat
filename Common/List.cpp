#include "List.h"
#include <stdio.h>
#include <stdlib.h>


// Initialize the list
void initialize_list(List* list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

// Add element to the front of the list
void push_front(List* list, int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->prev = NULL;
    new_node->next = list->head;

    if (list->head != NULL) {
        list->head->prev = new_node;
    }
    else {
        list->tail = new_node; 
    }

    list->head = new_node;
    list->size++;
}

// Add element to the back of the list
void push_back(List* list, int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = list->tail;

    if (list->tail != NULL) {
        list->tail->next = new_node;
    }
    else {
        list->head = new_node; 
    }

    list->tail = new_node;
    list->size++;
}

// Remove element from the front of the list
void pop_front(List* list) {
    if (list->head == NULL) {
        return; // List is empty
    }

    Node* temp = list->head;
    list->head = list->head->next;

    if (list->head != NULL) {
        list->head->prev = NULL;
    }
    else {
        list->tail = NULL; 
    }

    free(temp);
    list->size--;
}

// Remove element from the back of the list
void pop_back(List* list) {
    if (list->tail == NULL) {
        return; // List is empty
    }

    Node* temp = list->tail;
    list->tail = list->tail->prev;

    if (list->tail != NULL) {
        list->tail->next = NULL;
    }
    else {
        list->head = NULL; 
    }

    free(temp);
    list->size--;
}

// Get the value at the front of the list
int front(const List* list) {
    return (list->head != NULL) ? list->head->data : -1; 
}

// Get the value at the back of the list
int back(const List* list) {
    return (list->tail != NULL) ? list->tail->data : -1; 
}

// Check if the list is empty
bool is_empty(const List* list) {
    return list->size == 0;
}

// Get the size of the list
size_t get_size(const List* list) {
    return list->size;
}

// Display the elements of the list
void display(const List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// Clear the list and free memory
void clear_list(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}
#include "pch.h"