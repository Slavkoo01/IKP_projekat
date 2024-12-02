#include "PublisherData.h"  

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"
bool compareSubscribers(void* sub1, void* sub2) {

    if  (((SubDataStruct*)sub1)->subscriberIdentificator == *((unsigned short*)sub2)) {
        return true;
    }
    else {
        return false;
    }
}

// Initialize the PubDataStruct
void initializePubDataStruct(PubDataStruct* pubData, unsigned short publisherId, unsigned short maxSubscribers, SOCKET* socket){
    pubData->socket = socket;
    pubData->maxSubscribers = maxSubscribers;
    pubData->publisherIdentificator = publisherId;     
    InitializeCriticalSection(&pubData->criticalSection);
    initialize_list(&(pubData->subscribersList), sizeof(SubDataStruct*));
}

//Deletes all the allocated stuff
void cleanupPubDataStruct(PubDataStruct* pubData) {
    pubData->socket = NULL;
    ListNode* currentNode = pubData->subscribersList.head;

    while (currentNode) {
        removePublisherId(((SubDataStruct*)(currentNode)), (pubData->publisherIdentificator));
        currentNode = currentNode->next;
    }
    clear_list(&(pubData->subscribersList));
    DeleteCriticalSection(&pubData->criticalSection);
}

// Add a subscriber (if there is space)
bool addSubscriber(PubDataStruct* pubData, unsigned short subscriberId, SubDataStruct* subData) {       
    EnterCriticalSection(&pubData->criticalSection);

    if ((unsigned short)get_size(&(pubData->subscribersList)) < pubData->maxSubscribers) {

        if (contains_data(&(pubData)->subscribersList, &subscriberId, compareSubscribers)) {        
            LeaveCriticalSection(&pubData->criticalSection);
            return true;                                            //our target to add the subscriber, and if already added then we got our target
        }

        push_front(&(pubData->subscribersList), (void*)subData);    //we added our pointer to the struct
        LeaveCriticalSection(&pubData->criticalSection);
        return true;  
    }

    LeaveCriticalSection(&pubData->criticalSection);
    return false;  
}

// Remove a subscriber (decrement count and clear the subscriber data)
void removeSubscriber(PubDataStruct* pubData, unsigned short subscriberId) {
    EnterCriticalSection(&pubData->criticalSection);
    remove_data(&(pubData->subscribersList), (void*)subscriberId, compareSubscribers);
    LeaveCriticalSection(&pubData->criticalSection);
}

//sending our message to the subscribers
void addMessageToSubscriberQueue(PubDataStruct* pubData, const char* message) {
    EnterCriticalSection(&pubData->criticalSection);
    ListNode* currentNode = pubData->subscribersList.head;

    while (currentNode) {
        pushMessage((SubDataStruct*)(currentNode->data), message);                          //Adding the message
        currentNode = currentNode->next;
    }

    LeaveCriticalSection(&pubData->criticalSection);
}

// Get the current number of subscribers
unsigned short getCurrentSubscribers(PubDataStruct* pubData) {
    EnterCriticalSection(&pubData->criticalSection);
    unsigned short count = get_size(&(pubData->subscribersList));
    LeaveCriticalSection(&pubData->criticalSection);
    return count;
}

