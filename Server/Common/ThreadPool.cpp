#include "pch.h"
#include "ThreadPool.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

//Pool Initialization
void initialize_pool(ThreadPool* pool, size_t num_threads) {    
    pool->num_threads = num_threads;                                 //PoolSize
    pool->threads = (HANDLE*)malloc(sizeof(HANDLE) * num_threads);   //for the handlers to have enough place
    initialize_list(&pool->task_list, sizeof(TaskNode*));             // Initialize the list
    pool->mutex = CreateMutex(NULL, FALSE, NULL);                    //creating Mutex for sync access List
    pool->cond = CreateEvent(NULL, FALSE, FALSE, NULL);              //event that indicates that we got a new task
    pool->stop = false;                                         
    pool->running_threads = 0;

    for (size_t i = 0; i < num_threads; ++i) {              
        pool->threads[i] = CreateThread(NULL, 0, worker_thread, (void*)pool, 0, NULL);
    }
}

void enqueue_task(ThreadPool* pool, void (*task)(void*), void* arg) {

    TaskNode* new_task = (TaskNode*)malloc(sizeof(TaskNode));       ////new Function-arg pair to be executed by one of the working threads
    if (new_task == NULL) {
        return;                                                      
    }         

    if (pool->stop) {
        return;
    }

    new_task->task = task;
    new_task->arg = arg;

    WaitForSingleObject(pool->mutex, INFINITE);                     //waiting for the mutex, if other thread currently accessing a node, not to have inconsistent state
    push_back(&pool->task_list, &new_task);                         // Add task to the list
    SetEvent(pool->cond);                                           // Signal waiting threads that somebody can take the  new task
    ReleaseMutex(pool->mutex);                                      //realsing the list sync thread
}

// Worker thread function
DWORD WINAPI worker_thread(LPVOID arg) {                            //LPVOID its kinda a spec void
    ThreadPool* pool = (ThreadPool*)arg;            

    while (true) {
        WaitForSingleObject(pool->mutex, INFINITE);                 //trying to access a task to execute it

        while (is_empty(&pool->task_list) && !pool->stop) {         //if there is no task, and poolDestroy didn't got called
            ReleaseMutex(pool->mutex);                              //realising the list, to others to be able to access it
            WaitForSingleObject(pool->cond, INFINITE);              //and now waiting for a task to be inserted to the list
            WaitForSingleObject(pool->mutex, INFINITE);             //task got inserted now just have to wait to have access for the list
        }

        if (pool->stop && is_empty(&pool->task_list)) {             //but again have to check the PoolIsDestroyed, and if somebody was faster then us
            ReleaseMutex(pool->mutex);  
            SetEvent(pool->cond);                                   //waking up the next one
            break;                                                  //if somebody got that task then we go back at the begining of the while
        }

        TaskNode** task_node = (TaskNode**)front(&pool->task_list);   //if we got the task, then we get from the list
        if (task_node != NULL) {

            TaskNode* task_helper_node = *task_node;

            pop_front(&pool->task_list);
            ++(pool->running_threads);

            ReleaseMutex(pool->mutex);  //granting access after getting our thread

            if (task_helper_node && (task_helper_node)->task) {
                (task_helper_node)->task((task_helper_node)->arg);                        // Executing the task
                free(task_helper_node);
            }
        }
        else {

            ReleaseMutex(pool->mutex);                                  //granting access instantly
        }
       
        WaitForSingleObject(pool->mutex, INFINITE);                 
        --(pool->running_threads);
        ReleaseMutex(pool->mutex);
    }
    return 0;
}

// Destroy the thread pool and free resources
void destroy_pool(ThreadPool* pool) {
    WaitForSingleObject(pool->mutex, INFINITE);                    
    pool->stop = true;                                              //signalising the end
    ReleaseMutex(pool->mutex);                                      
    SetEvent(pool->cond);                                           // Wake up all waiting threads

    for (size_t i = 0; i < pool->num_threads; ++i) {                //clean up the handlers     (for the server we will have to close the sockets from the outside
        WaitForSingleObject(pool->threads[i], INFINITE);            //maybe a main list where we puting a "Copy" of the socket that got sent to the working thread and closing it
        CloseHandle(pool->threads[i]);                              //like that the threads will be executed and will get cleaned
    }

    free(pool->threads);
    CloseHandle(pool->mutex);
    CloseHandle(pool->cond);
    clear_list(&pool->task_list); // Clear all tasks
}

unsigned short get_running_threads(ThreadPool* pool) {
    return pool->running_threads;
}

