#include "Dictionary.h"
#include <stdlib.h>
#include <stdio.h>


// Initialize dictionary
void initialize_dictionary(Dictionary* dict) {
    dict->head = NULL;
    dict->size = 0;
}

// Add or update an entry
void add_entry(Dictionary* dict, int key, int value) {
    DictNode* current = dict->head;

    while (current != NULL) {
        if (current->key == key) {
            current->value = value; // Update value if key exists
            return;
        }
        current = current->next;
    }

    // Add a new key-value pair
    DictNode* new_node = (DictNode*)malloc(sizeof(DictNode));
    new_node->key = key;
    new_node->value = value;
    new_node->next = dict->head;

    dict->head = new_node;
    dict->size++;
}

// Get value for a given key
bool get_value(const Dictionary* dict, int key, int* value) {
    DictNode* current = dict->head;

    while (current != NULL) {
        if (current->key == key) {
            *value = current->value;
            return true;
        }
        current = current->next;
    }

    return false; // Key not found
}

// Remove an entry by key
void remove_entry(Dictionary* dict, int key) {
    DictNode* current = dict->head;
    DictNode* previous = NULL;

    while (current != NULL) {
        if (current->key == key) {
            if (previous == NULL) {
                dict->head = current->next; // Remove head
            }
            else {
                previous->next = current->next; // Remove non-head
            }

            free(current);
            dict->size--;
            return;
        }

        previous = current;
        current = current->next;
    }
}

// Display dictionary
void display_dictionary(const Dictionary* dict) {
    DictNode* current = dict->head;

    while (current != NULL) {
        printf("%d: %d\n", current->key, current->value);
        current = current->next;
    }
}

// Check if dictionary is empty
bool is_empty_dictionary(const Dictionary* dict) {
    return dict->size == 0;
}

// Get dictionary size
size_t get_dictionary_size(const Dictionary* dict) {
    return dict->size;
}

// Clear dictionary
void clear_dictionary(Dictionary* dict) {
    DictNode* current = dict->head;

    while (current != NULL) {
        DictNode* next = current->next;
        free(current);
        current = next;
    }

    dict->head = NULL;
    dict->size = 0;
}
#include "pch.h"