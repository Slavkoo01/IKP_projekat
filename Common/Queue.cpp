#include "Queue.h"
#include <stdlib.h>
#include <stdio.h>

// Initialize the queue
void initialize_queue(Queue* queue) {
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

// Add an element to the queue
void enqueue(Queue* queue, int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;

    if (queue->rear != NULL) {
        queue->rear->next = new_node;
    }
    else {
        queue->front = new_node; 
    }

    queue->rear = new_node;
    queue->size++;
}

// Remove an element from the queue
void dequeue(Queue* queue) {
    if (queue->front == NULL) {
        return; 
    }

    Node* temp = queue->front;
    queue->front = queue->front->next;

    if (queue->front == NULL) {
        queue->rear = NULL; 
    }

    free(temp);
    queue->size--;
}

// Get the front element of the queue
int peek(const Queue* queue) {
    return (queue->front != NULL) ? queue->front->data : -1; 
}

// Check if the queue is empty
bool is_empty(const Queue* queue) {
    return queue->size == 0;
}

// Get the size of the queue
size_t get_size(const Queue* queue) {
    return queue->size;
}

// Clear the queue and free memory
void clear_queue(Queue* queue) {
    Node* current = queue->front;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}
#include "pch.h"