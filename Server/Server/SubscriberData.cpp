#include "SubscriberData.h"

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"
bool comparePublisherID(void* sub1, void* sub2) {

    if ( *((unsigned short*)sub1) == *((unsigned short*)sub2)) {
        return true;
    }
    else {
        return false;
    }
}

//Initialize the SubDataStruct
void initializeSubDataStruct(SubDataStruct* subData) {
    initialize_queue(&(subData->messageQueue),DEFAULT_MESSAGE_SIZE);
    initialize_list(&(subData->subscribedPublishers), sizeof(unsigned short));       
    InitializeCriticalSection(&subData->criticalSection);
    subData->semaphore = CreateSemaphore(nullptr, 0, LONG_MAX, nullptr);              //?Adding here check for errors, also we shoudl add to the other methods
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
    enqueue(&(subData->messageQueue),(void*)message);
    LeaveCriticalSection(&subData->criticalSection);
    ReleaseSemaphore(subData->semaphore, 1, nullptr);                       // Signal that a new message is available
}

// Get a message from the queue
const char* getMessage(SubDataStruct* subData) {
    EnterCriticalSection(&subData->criticalSection);
    if (is_empty(&(subData->messageQueue))) {
        LeaveCriticalSection(&subData->criticalSection);
        return NULL;                                                        //we shouldn't be able to get in that part but better to check it
    }
    const char* message = (const char*)peek(&(subData->messageQueue));      //getting the first message, after we sokcet.send finished then we call dequeuMessage
    LeaveCriticalSection(&subData->criticalSection);
    return message;
}

//after we got the message with getMessage, and we sent out, we can now dequeue
void dequeueMessage(SubDataStruct* subData) {
    EnterCriticalSection(&subData->criticalSection);
    if (is_empty(&(subData->messageQueue))) {
        LeaveCriticalSection(&subData->criticalSection);
        return;
    }
    dequeue(&(subData->messageQueue));
    LeaveCriticalSection(&subData->criticalSection);
}

//adding a new publisherId to the list
void addPublisherId(SubDataStruct* subData,unsigned short publisherId){
    EnterCriticalSection(&subData->criticalSection);
    if (contains_data(&(subData->subscribedPublishers), &publisherId, comparePublisherID)) {
        LeaveCriticalSection(&subData->criticalSection);                         //publisher already added
        return;
    }
    push_front(&(subData->subscribedPublishers), &publisherId);
    LeaveCriticalSection(&subData->criticalSection);
}

///if the publisher connection closes, or the pubsubManager unsubscribe us
void removePublisherId(SubDataStruct* subData, unsigned short publisherId) {
    EnterCriticalSection(&subData->criticalSection);
    remove_data(&(subData->subscribedPublishers), &publisherId, comparePublisherID);
    LeaveCriticalSection(&subData->criticalSection);
    ReleaseSemaphore(subData->semaphore, 1, nullptr);                       // thread like that will wake up and check if there is any subscribtion left
}

//if the thread should close or not
bool shouldCloseConnection(SubDataStruct* subData) {               
    EnterCriticalSection(&subData->criticalSection);                
    bool shouldClose = (get_size(&(subData->subscribedPublishers)) == 0);
    LeaveCriticalSection(&subData->criticalSection);
    return shouldClose;
}