#include "SubscriberData.h"

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"
bool compareSubscriberID(void* sub1, void* sub2) {

    if ( *((int*)sub1) == *((int*)sub2)) {
        return true;
    }
    else {
        return false;
    }
}


//Initialize the SubDataStruct
void initializeSubDataStruct(SubDataStruct* subData) {
    initialize_queue(&(subData->messageQueue),DEFAULT_MESSAGE_SIZE);
    initialize_list(&(subData->publisherWeSubscribed), sizeof(unsigned short));       //here we can add the id's where we subscribed
    InitializeCriticalSection(&subData->criticalSection);
    subData->semaphore = CreateSemaphore(nullptr, 0, LONG_MAX, nullptr);     //Adding here check for errors, also we shoudl add to the other methods
}

//Clean up the SubDataStruct
void cleanupSubDataStruct(SubDataStruct* subData) {
    clear_queue(&(subData->messageQueue));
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
        return NULL;                                                       //we shouldn't be able to get in that part but better to check it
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

// Increment the subscription counter
void incrementSubscription(SubDataStruct* subData) {
    EnterCriticalSection(&subData->criticalSection);
    ++subData->subscriptionCount;
    LeaveCriticalSection(&subData->criticalSection);
}

// Decrement the subscription counter
void decrementSubscription(SubDataStruct* subData) {
    EnterCriticalSection(&subData->criticalSection);
    --subData->subscriptionCount;
    if (subData->subscriptionCount == 0) {
        ReleaseSemaphore(subData->semaphore, 1, NULL);              //like that we will woke up the subThread and if the messageQueue is empty
    }                                                               // and current number is zero then closing, that can be usefull when publisher  
    LeaveCriticalSection(&subData->criticalSection);                //disconnects, or at the end of the app
}

///TODO test;
void addPublisherId(SubDataStruct* subData,unsigned short publisherId){
    EnterCriticalSection(&subData->criticalSection);
    push_front(&(subData->publisherWeSubscribed), &publisherId);
    LeaveCriticalSection(&subData->criticalSection);
}
///TODO test;
void removePublisherId(SubDataStruct* subData, unsigned short publisherId) {
    EnterCriticalSection(&subData->criticalSection);
    remove_data(&(subData->publisherWeSubscribed), &publisherId, compareSubscriberID);
    LeaveCriticalSection(&subData->criticalSection);
}

//in the subThreadHandler we should first to ensure that the pointer in the pubDataStruct got removed,
// so we first should access the list inside the subscriberDataLStruct, and like that to remove each of the references to our(pubDataStruct)
// bcs can happen that pubThreadHandler want to add message to us but we got deleted, and the pointer is pointing to invalid address
// and i think like that we can't have access to invalid addresses
// Check if the connection should close
bool shouldCloseConnection(SubDataStruct* subData) {               
    EnterCriticalSection(&subData->criticalSection);                
    bool shouldClose = (subData->subscriptionCount == 0);
    LeaveCriticalSection(&subData->criticalSection);
    return shouldClose;
}




