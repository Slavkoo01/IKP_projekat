#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>
#include <stdbool.h>

// Node structure for Queue
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Queue structure
typedef struct Queue {
    Node* front;
    Node* rear;
    size_t size;
} Queue;

// Function prototypes
void initialize_queue(Queue* queue);
void enqueue(Queue* queue, int value);
void dequeue(Queue* queue);
int peek(const Queue* queue);
bool is_empty(const Queue* queue);
size_t get_size(const Queue* queue);
void clear_queue(Queue* queue);

#endif // QUEUE_H
