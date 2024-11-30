#include "PublisherData.h"  

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"
bool compareSubscribers(void* sub1, void* sub2) {

    if  (((SubDataStruct*)sub1)->subscriberIdentificator == *((int*)sub2)) {
        return true;
    }
    else {
        return false;
    }
}

// Initialize the PubDataStruct
void initializePubDataStruct(PubDataStruct* pubData, unsigned short publisherId, int maxSubscribers, SOCKET* socket){
    pubData->socket = socket;
    pubData->currentSubscribers = 0;
    pubData->maxSubscribers = maxSubscribers;
    pubData->publisherIdentificator = publisherId;      //i think maybe we don't have to save the id here, but why not.
    InitializeCriticalSection(&pubData->criticalSection);
    initialize_list(&(pubData->subscribersList), sizeof(SubDataStruct*));
}

//Deletes all the allocated stuff
void cleanupPubDataStruct(PubDataStruct* pubData) {
    pubData->socket = NULL;
    ListNode* currentNode = pubData->subscribersList.head;

    while (currentNode) {

        //maybe one last some default message to send out, like Publisher publish no more message, like tha subscribers to get some kind of information
        decrementSubscription(((SubDataStruct*)(currentNode->data)));           //for  decrementing the subscriptionNumber for the SubThreads
        currentNode = currentNode->next;
    }
    clear_list(&(pubData->subscribersList));
    DeleteCriticalSection(&pubData->criticalSection);
}

// Add a subscriber (if there is space)
bool addSubscriber(PubDataStruct* pubData, int subscriberId, SubDataStruct* subData) {
    EnterCriticalSection(&pubData->criticalSection);

    if (pubData->currentSubscribers < pubData->maxSubscribers) {

        push_front(&(pubData->subscribersList), (void*)subData);    //we added our pointer to the struct
        LeaveCriticalSection(&pubData->criticalSection);
        return true;  
    }

    LeaveCriticalSection(&pubData->criticalSection);
    return false;  
}

// Remove a subscriber (decrement count and clear the subscriber data)
void removeSubscriber(PubDataStruct* pubData, int subscriberId) {
    EnterCriticalSection(&pubData->criticalSection);
    remove_data(&(pubData->subscribersList), (void*)subscriberId, compareSubscribers);
    LeaveCriticalSection(&pubData->criticalSection);
}

// Push a message to a specific subscriber (by subscriber ID)
void addMessageToSubscriberQueue(PubDataStruct* pubData, int subscriberId, const char* message) {

    EnterCriticalSection(&pubData->criticalSection);

    ListNode* currentNode = pubData->subscribersList.head;

    while (currentNode) {
        pushMessage((SubDataStruct*)(currentNode->data), message);                          //Adding the message
        currentNode = currentNode->next;
    }

    LeaveCriticalSection(&pubData->criticalSection);
}

// Get the current number of subscribers
int getCurrentSubscribers(PubDataStruct* pubData) {
    EnterCriticalSection(&pubData->criticalSection);
    int count = pubData->currentSubscribers;
    LeaveCriticalSection(&pubData->criticalSection);
    return count;
}

// Check if there are any subscribers                          
bool hasSubscribers(PubDataStruct* pubData) {
    EnterCriticalSection(&pubData->criticalSection);
    bool hasSubs = (pubData->currentSubscribers > 0);
    LeaveCriticalSection(&pubData->criticalSection);
    return hasSubs;
}

