#include "pch.h"
#include "List.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void initialize_list(List* list, size_t data_size) {
    list->head = list->tail = NULL;
    list->data_size = data_size;
    list->size = 0;
}

void push_front(List* list, void* data) {
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    new_node->data = malloc(list->data_size);
    memcpy(new_node->data, data, list->data_size);
    new_node->next = list->head;
    new_node->prev = NULL;

    if (list->head) list->head->prev = new_node;
    else list->tail = new_node;

    list->head = new_node;
    list->size++;
    //std::cout << "push_front storing: " << new_node->data << std::endl;
}

void push_front_by_pointer(List* list, void* data) {
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    new_node->data = data;
    new_node->next = list->head;
    new_node->prev = NULL;

    if (list->head) list->head->prev = new_node;
    else list->tail = new_node;

    list->head = new_node;
    list->size++;
   // std::cout << "push_front storing: " << new_node->data << std::endl;
}

void push_back(List* list, void* data) {
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    new_node->data = malloc(list->data_size);
    memcpy(new_node->data, data, list->data_size);
    new_node->prev = list->tail;
    new_node->next = NULL;

    if (list->tail) list->tail->next = new_node;
    else list->head = new_node;

    list->tail = new_node;
    list->size++;
}

void pop_front(List* list) {
    if (!list->head) return;

    ListNode* temp = list->head;
    list->head = list->head->next;
    if (list->head) list->head->prev = NULL;
    else list->tail = NULL;

    free(temp->data);
    free(temp);
    list->size--;
}

void pop_back(List* list) {
    if (!list->tail) return;

    ListNode* temp = list->tail;
    list->tail = list->tail->prev;
    if (list->tail) list->tail->next = NULL;
    else list->head = NULL;

    free(temp->data);
    free(temp);
    list->size--;
}

void* front(const List* list) {
    return list->head ? list->head->data : NULL;
}

void* back(const List* list) {
    return list->tail ? list->tail->data : NULL;
}

bool is_empty(const List* list) {
    return list->size == 0;
}

size_t get_size(const List* list) {
    return list->size;
}

void display_list(const List* list, void (*print_func)(void*)) {
    ListNode* current = list->head;
    while (current) {
        print_func(current->data);
        current = current->next;
    }
    printf("\n");
}

void clear_list(List* list) {
    while (!is_empty(list)) {
        pop_front(list);
    }
}

void remove_data(List* list, void* data, bool (*compare_func)(void*, void*)) {
    if (is_empty(list)) return;

    ListNode* current = list->head;

    while (current) {

        if (compare_func(&current->data, data)) {      

            if (current->prev) {                                                 
                current->prev->next = current->next;
            }
            else {
                list->head = current->next;
            }

            if (current->next) {
                current->next->prev = current->prev;
            }
            else {
                list->tail = current->prev;
            }

            free(current->data);
            free(current);
            list->size--;
            return;  
        }
        current = current->next;
    }
}

bool contains_data(List* list, void* data, bool (*compare_func)(void*, void*)) {
    if (is_empty(list)) return false;

    ListNode* current = list->head;

    while (current) {

        if (compare_func(current->data, data)) {

            return true;
        }
        current = current->next;
    }

    return false;
}
