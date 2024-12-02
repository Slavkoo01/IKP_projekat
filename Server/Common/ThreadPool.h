#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <windows.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "List.h"


// Task structure to hold task function and argument
typedef struct TaskNode {
    void (*task)(void*);  // Task function
    void* arg;            // Task argument
} TaskNode;

// Thread pool structure
typedef struct ThreadPool {
    HANDLE* threads;                // Array of worker threads, that threads will be created at the init and we can add a function to execute them
    size_t num_threads;             // Number of threads in the pool, PoolSize
    List task_list;                 // Linked list for storing tasks, incoming task which we want to execute it will be placed here
    HANDLE mutex;                   // Mutex for synchronizing access to the task list
    HANDLE cond;                    // Condition variable for signaling threads
    unsigned short running_threads; //number of running threads
    bool stop;                      // Flag to indicate thread pool shutdown
} ThreadPool;

// Function prototypes for managing the thread pool
void initialize_pool(ThreadPool* pool, size_t num_threads);
void destroy_pool(ThreadPool* pool);
void enqueue_task(ThreadPool* pool, void (*task)(void*), void* arg);
DWORD WINAPI worker_thread(LPVOID arg);
unsigned short get_running_threads(ThreadPool* pool);

#endif // THREAD_POOL_