#include "pch.h"
#include "Queue.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void initialize_queue(Queue* queue, size_t data_size) {
    queue->front = queue->rear = NULL;
    queue->data_size = data_size;
    queue->size = 0;
}

void enqueue(Queue* queue, void* data) {
    QueueNode* new_node = (QueueNode*)malloc(sizeof(QueueNode));
    new_node->data = malloc(queue->data_size);
    memcpy(new_node->data, data, queue->data_size);
    new_node->next = NULL;

    if (queue->rear) queue->rear->next = new_node;
    else queue->front = new_node;

    queue->rear = new_node;
    queue->size++;
}

void dequeue(Queue* queue) {
    if (!queue->front) return;

    QueueNode* temp = queue->front;
    queue->front = queue->front->next;
    if (!queue->front) queue->rear = NULL;

    free(temp->data);
    free(temp);
    queue->size--;
}

void* peek(const Queue* queue) {
    if(queue != NULL){
    return queue->front ? queue->front->data : NULL;
    }
    else {
        return NULL;
    }
}

bool is_empty(const Queue* queue) {
    return queue->size == 0;
}

size_t get_size(const Queue* queue) {
    return queue->size;
}

void clear_queue(Queue* queue) {
    while (!is_empty(queue)) {
        dequeue(queue);
    }
}
