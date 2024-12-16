#include "PublisherData.h"  
#include <iostream>

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"
bool compareSubscribers(void* sub1, void* sub2) {

    if  ((*((SubDataStruct**)sub1))->subIdentificator == (unsigned short)sub2) {
        return true;
    }
    else {
        return false;
    }
}

// Initialize the PubDataStruct
void initializePubDataStruct(PubDataStruct* pubData, unsigned short publisherId, unsigned short maxSubscribers, SOCKET socket){
    pubData->socket = socket;
    pubData->maxSubscribers = maxSubscribers;
    pubData->publisherIdentificator = publisherId;     
    InitializeCriticalSection(&pubData->criticalSection);
    initialize_list(&(pubData->subscribersList), sizeof(SubDataStruct*));
}

// Add a subscriber 
bool addSubscriber(PubDataStruct* pubData, unsigned short subscriberId, SubDataStruct* subData) {  
    EnterCriticalSection(&pubData->criticalSection);


    if ((unsigned short)get_size(&(pubData->subscribersList)) <= pubData->maxSubscribers) {


        if (contains_data(&(pubData)->subscribersList, (void*)subscriberId, compareSubscribers)) {        
            LeaveCriticalSection(&pubData->criticalSection);
            return false;                                            
        }

        push_front(&(pubData->subscribersList), (void*)(&subData));    //we added our pointer to the struct
        LeaveCriticalSection(&pubData->criticalSection);
        return true;  
    }

    LeaveCriticalSection(&pubData->criticalSection);
    return false;  
}

//Adding the messages to the subscribers queues
void addMessageToSubscriberQueue(PubDataStruct* pubData, const char* message) {
    //display_list(&pubData->subscribersList, printsubList);
    EnterCriticalSection(&pubData->criticalSection);

    ListNode* currentNode = pubData->subscribersList.head;
    SubDataStruct** temp;

    while (currentNode) {
        temp = (SubDataStruct**)currentNode->data;
        pushMessage(*(temp), message);                         
        currentNode = currentNode->next;
    }
    LeaveCriticalSection(&pubData->criticalSection);
}

// Get the current number of subscribers
unsigned short getCurrentSubscribers(PubDataStruct* pubData) {
    EnterCriticalSection(&pubData->criticalSection);
    unsigned short count =(unsigned short)get_size(&(pubData->subscribersList));
    LeaveCriticalSection(&pubData->criticalSection);
    return count;
}

//Deletes all the allocated stuff
void cleanupPubDataStruct(PubDataStruct* pubData) {
    closesocket(pubData->socket);
    pubData->socket = NULL;
    clear_list(&(pubData->subscribersList));
    DeleteCriticalSection(&pubData->criticalSection);
}

// Remove a subscriber from the publisherDataStruct
void removeSubscriber(PubDataStruct* pubData, unsigned short subscriberId) {
    EnterCriticalSection(&pubData->criticalSection);
    remove_data(&(pubData->subscribersList), (void*)subscriberId, compareSubscribers);
    LeaveCriticalSection(&pubData->criticalSection);
}

//Changing the MaxSubscriber number
bool changeMaxSubscriber(PubDataStruct* pubData, unsigned short maxSubscribers) {
    EnterCriticalSection(&pubData->criticalSection);
    if (maxSubscribers > 0) {
        pubData->maxSubscribers = maxSubscribers;
        LeaveCriticalSection(&pubData->criticalSection);
        return true;
    }
    LeaveCriticalSection(&pubData->criticalSection);
    return false;
}