#include "SubscriberData.h"

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"
bool comparePublishers(void* sub1, void* sub2) {

    if (*((unsigned short*)sub1) == *((unsigned short*)sub2)) {
        return true;
    }
    else {
        return false;
    }
}

//Initialize the SubDataStruct
void initializeSubDataStruct(SubDataStruct* subData, unsigned short subIdentificator, SOCKET socket) {
    subData->socket = socket;
    subData->semaphore = CreateSemaphore(nullptr, 0, LONG_MAX, nullptr);   
    subData->subIdentificator = subIdentificator;
    initialize_queue(&(subData->messageQueue), DEFAULT_MESSAGE_SIZE);
    initialize_list(&(subData->subscribedPublishers), sizeof(unsigned short));
    InitializeCriticalSection(&subData->criticalSection);
}

//Clean up the SubDataStruct
void cleanupSubDataStruct(SubDataStruct* subData) {
    clear_queue(&(subData->messageQueue));
    clear_list(&(subData->subscribedPublishers));
    DeleteCriticalSection(&subData->criticalSection);
    CloseHandle(subData->semaphore);
}

// Push a message into the queue
void pushMessage(SubDataStruct* subData, const char* message) {
    
    EnterCriticalSection(&subData->criticalSection);
    enqueue(&(subData->messageQueue), (void*)message);
    LeaveCriticalSection(&subData->criticalSection);
    ReleaseSemaphore(subData->semaphore, 1, nullptr);                       // Signal that a new message is available
}

// Accesing a message from the queue (first getMessage, after we sent it, then dequeueMessage)
char* getMessage(SubDataStruct* subData) {
    EnterCriticalSection(&subData->criticalSection);
    if (is_empty(&(subData->messageQueue))) {
        LeaveCriticalSection(&subData->criticalSection);
        return NULL;                                                        
    }
    char* message = (char*)peek(&(subData->messageQueue));      
    LeaveCriticalSection(&subData->criticalSection);
    return message;
}

//Removing the message from the queue
void dequeueMessage(SubDataStruct* subData) {
    EnterCriticalSection(&subData->criticalSection);
    if (is_empty(&(subData->messageQueue))) {
        LeaveCriticalSection(&subData->criticalSection);
        return;
    }
    dequeue(&(subData->messageQueue));
    LeaveCriticalSection(&subData->criticalSection);
}

//Add a new publisherId to the list
void addPublisherId(SubDataStruct* subData, unsigned short publisherId) {
    EnterCriticalSection(&subData->criticalSection);
    if (contains_data(&(subData->subscribedPublishers), &publisherId, comparePublishers)) {   
        LeaveCriticalSection(&subData->criticalSection);                    
        return;
    }
    push_front(&(subData->subscribedPublishers), &publisherId);
    LeaveCriticalSection(&subData->criticalSection);
}

///if the publisher connection closes, or the pubsubManager unsubscribe us
void removePublisherId(SubDataStruct* subData, unsigned short publisherId) {
    EnterCriticalSection(&subData->criticalSection);                           
    remove_data(&(subData->subscribedPublishers), &publisherId, comparePublishers);
    LeaveCriticalSection(&subData->criticalSection);                     
}

//If we should close the thread or not (Not in use)
bool shouldCloseConnection(SubDataStruct* subData) {
    EnterCriticalSection(&subData->criticalSection);
    bool shouldClose = (get_size(&(subData->subscribedPublishers)) == 0);
    LeaveCriticalSection(&subData->criticalSection);
    return shouldClose;
}