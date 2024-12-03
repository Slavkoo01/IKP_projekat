#include "ServerData.h"

bool compareSubsciberID(void* sub1, void* sub2) {
    if(*((unsigned short*)sub2) == *((unsigned short*)sub1)) {
        return true;
    }
    else {
        return false;
    }
}

bool comparePublisherID(void* pub1, void* pub2) {
    if (*((unsigned short*)pub2) == *((unsigned short*)pub1)) {
        return true;
    }
    else {
        return false;
    }
}
//adding param:, DWORD(WINAPI* subReqHandler)(LPVOID))
void initializeServerDataStruct(ServerDataStruct* serverData, DWORD(WINAPI* pubReqHandler)(LPVOID)){

    initialize_dictionary(&(serverData->PublishersDictionary), sizeof(unsigned short), sizeof(PubDataStruct*));
    initialize_dictionary(&(serverData->SubscriberDictionary), sizeof(unsigned short), sizeof(SubDataStruct*));
    initialize_list(&(serverData->PublisherIdList), sizeof(unsigned short));
    initialize_list(&(serverData->SubscriberIdList), sizeof(unsigned short));
    initialize_pool(&(serverData->PubHandlerThreadPool), THREADPOOL_SIZE);
    initialize_pool(&(serverData->SubHandlerThreadPool), THREADPOOL_SIZE);
    InitializeCriticalSection(&serverData->criticalSection);

    serverData->publisherHandlerThread= CreateThread(NULL, 0, pubReqHandler, (void*)serverData, 0, NULL);
    //serverData->subscriberHandlerThread= CreateThread(NULL, 0, subReqHandler, (void*)serverData, 0, NULL);
}

void cleanuUpServerDataStruct(ServerDataStruct* serverData) {

    //TODO here closing the PubSubManager THREAD, must be done first, not accidentally doing something on the dicts

    closesocket(serverData->publiserListener);                          //closing the Listeners, so no more new Connection will be created
    closesocket(serverData->subscriberListener);                        //the RequestThreads like that will be closed 
    WaitForSingleObject(serverData->publisherHandlerThread, INFINITE);  //bcs we closed the socket and iResult<0 we breaking the while(true) loop
    WaitForSingleObject(serverData->subscriberHandlerThread, INFINITE); //waiting for threads to be closed

    ListNode* Publisher = (serverData->PublisherIdList).head;

    unsigned short id = 0;
    PubDataStruct* pubData;

    while (Publisher) {                     //for subscribers no need bcs they will be forced to close themself bcs subscriptionNum==0;
        id =*((unsigned short*)Publisher->data);
        if (get_value(&(serverData->PublishersDictionary), &id, &pubData, comparePublisherID)) {
            closesocket((*pubData).socket);
        }
                                                                    //like that we close all the pubSockets->
        Publisher = Publisher->next;                                //The threads will close on own
    }                                                               //All thread will access the SubDictionaries
                                                                    //and decrement the currentPublisher
                                                                    //at the end the publisher will have SubCount==0
    destroy_pool(&(serverData->PubHandlerThreadPool));
    destroy_pool(&(serverData->SubHandlerThreadPool));
    clear_dictionary(&(serverData->PublishersDictionary));
    clear_dictionary(&(serverData->SubscriberDictionary));
    clear_list(&(serverData->PublisherIdList));
    clear_list(&(serverData->SubscriberIdList));
    DeleteCriticalSection(&serverData->criticalSection);

    WSACleanup();
}

bool addPublisher(ServerDataStruct* serverData, PubDataStruct* pubDataStruct) {
    EnterCriticalSection(&serverData->criticalSection);

    if (contains_value(&(serverData->PublishersDictionary), &pubDataStruct->publisherIdentificator, comparePublisherID)) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }

    add_entry(&(serverData->PublishersDictionary), &pubDataStruct->publisherIdentificator, &pubDataStruct);
    push_front(&(serverData->PublisherIdList), &(pubDataStruct->publisherIdentificator));
    LeaveCriticalSection(&serverData->criticalSection);
    return true;
}

bool addSubscriber(ServerDataStruct* serverData, SubDataStruct* subDataStruct) {
    EnterCriticalSection(&serverData->criticalSection);

    if (contains_value(&(serverData->SubscriberDictionary), &subDataStruct->subscriberIdentificator, compareSubsciberID)) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }
    add_entry(&(serverData->SubscriberDictionary), &subDataStruct->subscriberIdentificator, &subDataStruct);
    push_front(&(serverData->SubscriberIdList), &(subDataStruct->subscriberIdentificator));
    LeaveCriticalSection(&serverData->criticalSection);
    return true;  
}

void removePublisher(ServerDataStruct* serverData, unsigned short publisherID) {
    EnterCriticalSection(&serverData->criticalSection);
    remove_entry(&(serverData->PublishersDictionary), &publisherID, comparePublisherID);
    remove_data(&(serverData->PublisherIdList), &publisherID, comparePublisherID);
    LeaveCriticalSection(&serverData->criticalSection);
}

void removeSubscriber(ServerDataStruct* serverData, unsigned short subscriberID) {
    EnterCriticalSection(&serverData->criticalSection);
    remove_entry(&(serverData->SubscriberDictionary), &subscriberID, comparePublisherID);
    remove_data(&(serverData->SubscriberIdList), &subscriberID, comparePublisherID);
    LeaveCriticalSection(&serverData->criticalSection);
}
