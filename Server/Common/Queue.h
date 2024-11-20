#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>
#include <stdbool.h>

// Node structure for the generic queue
typedef struct QueueNode {
    void* data;
    struct QueueNode* next;
} QueueNode;

// Queue structure
typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
    size_t data_size;
    size_t size;
} Queue;

// Function prototypes
void initialize_queue(Queue* queue, size_t data_size);
void enqueue(Queue* queue, void* data);
void dequeue(Queue* queue);
void* peek(const Queue* queue);
bool is_empty(const Queue* queue);
size_t get_size(const Queue* queue);
void clear_queue(Queue* queue);

#endif // QUEUE_H
