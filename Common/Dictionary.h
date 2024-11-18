#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <stddef.h>
#include <stdbool.h>

// Dictionary Node structure
typedef struct DictNode {
    int key;
    int value;
    struct DictNode* next;
} DictNode;

// Dictionary structure
typedef struct Dictionary {
    DictNode* head;
    size_t size;
} Dictionary;

// Function prototypes
void initialize_dictionary(Dictionary* dict);
void add_entry(Dictionary* dict, int key, int value);
bool get_value(const Dictionary* dict, int key, int* value);
void remove_entry(Dictionary* dict, int key);
void display_dictionary(const Dictionary* dict);
bool is_empty_dictionary(const Dictionary* dict);
size_t get_dictionary_size(const Dictionary* dict);
void clear_dictionary(Dictionary* dict);

#endif // DICTIONARY_H
