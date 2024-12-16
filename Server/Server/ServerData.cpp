#include "ServerData.h"

bool compareID(void* sub1, void* sub2) {
    if (*((unsigned short*)sub2) == *((unsigned short*)sub1)) {
        return true;
    }
    else {
        return false;
    }
}

//Init the ServerDataStruct
void initializeServerDataStruct(ServerDataStruct* serverData, DWORD(WINAPI* pubReqHandler)(LPVOID), DWORD(WINAPI* subReqHandler)(LPVOID), DWORD(WINAPI* subPubManager)(LPVOID)){

    initialize_dictionary(&(serverData->PublishersDictionary), sizeof(unsigned short), sizeof(PubDataStruct*));
    initialize_dictionary(&(serverData->SubscriberDictionary), sizeof(unsigned short), sizeof(SubDataStruct*));

    initialize_list(&(serverData->PublisherIdList), sizeof(unsigned short));
    initialize_list(&(serverData->SubscriberIdList), sizeof(unsigned short));

    initialize_pool(&(serverData->PubHandlerThreadPool), THREADPOOL_SIZE);
    initialize_pool(&(serverData->SubHandlerThreadPool), THREADPOOL_SIZE);
 
    InitializeCriticalSection(&serverData->criticalSection);

    serverData->publisherHandlerThread = CreateThread(NULL, 0, pubReqHandler, (void*)serverData, 0, NULL);
    serverData->subscriberHandlerThread = CreateThread(NULL, 0, subReqHandler, (void*)serverData, 0, NULL);
    serverData->subPubHandlerThread = CreateThread(NULL, 0, subPubManager, (void*)serverData, 0, NULL);
}

//CleanUp the ServerDataStruct
void cleanuUpServerDataStruct(ServerDataStruct* serverData) {

    closesocket(serverData->publiserListener);                         
    closesocket(serverData->subscriberListener);                     
    closesocket(serverData->subPubListener);
    closesocket(serverData->acceptedSubPub);
    WaitForSingleObject(serverData->publisherHandlerThread, INFINITE);  
    WaitForSingleObject(serverData->subscriberHandlerThread, INFINITE); 
    WaitForSingleObject(serverData->subPubHandlerThread, INFINITE); 

    CloseHandle(serverData->publisherHandlerThread);
    CloseHandle(serverData->subscriberHandlerThread);
    CloseHandle(serverData->subPubHandlerThread);


    ListNode* listNode = (serverData->PublisherIdList).head;

    unsigned short id = 0;
    PubDataStruct* pubData;
    SubDataStruct* subData;

    while (listNode) {
        id =*((unsigned short*)listNode->data);
        if (get_value(&(serverData->PublishersDictionary), &id, &pubData, compareID)) {
            closesocket((*pubData).socket);
        }
                                                                    
        listNode = listNode->next;
    }           

    listNode = (serverData->SubscriberIdList).head;

    while (listNode) {
        id = *((unsigned short*)listNode->data);
        if (get_value(&(serverData->SubscriberDictionary), &id, &subData, compareID)) {
            closesocket((*subData).socket);
        }

        listNode = listNode->next;
    }

    destroy_pool(&(serverData->PubHandlerThreadPool));
    destroy_pool(&(serverData->SubHandlerThreadPool));
    clear_dictionary(&(serverData->PublishersDictionary));
    clear_dictionary(&(serverData->SubscriberDictionary));
    clear_list(&(serverData->PublisherIdList));
    clear_list(&(serverData->SubscriberIdList));
    DeleteCriticalSection(&serverData->criticalSection);

}

//Add a PubDataStruct to the ServerDataStruct
bool addPublisher(ServerDataStruct* serverData, PubDataStruct* pubDataStruct) {
    EnterCriticalSection(&serverData->criticalSection);

    if (contains_value(&(serverData->PublishersDictionary), &pubDataStruct->publisherIdentificator, compareID)) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }

    add_entry(&(serverData->PublishersDictionary), &pubDataStruct->publisherIdentificator, &pubDataStruct);
    push_front(&(serverData->PublisherIdList), &pubDataStruct->publisherIdentificator);

    LeaveCriticalSection(&serverData->criticalSection);
    return true;
}

//Add a SubDataStruct to the ServerDataStruct
bool addSubscriber(ServerDataStruct* serverData, SubDataStruct* subDataStruct) {
    EnterCriticalSection(&serverData->criticalSection);

    if (contains_value(&(serverData->SubscriberDictionary), &subDataStruct->subIdentificator, compareID)) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }

    add_entry(&(serverData->SubscriberDictionary), &subDataStruct->subIdentificator, &subDataStruct);
    push_front(&(serverData->SubscriberIdList), &(subDataStruct->subIdentificator));

    LeaveCriticalSection(&serverData->criticalSection);
    return true;  
}

//Remove a PubDataStruct from the ServerDataStruct
void removePublisher(ServerDataStruct* serverData, PubDataStruct* pubData) {
    EnterCriticalSection(&serverData->criticalSection);

    ListNode* subscriber = (pubData->subscribersList).head;

    SubDataStruct** subData;

    while (subscriber) {
        subData = (SubDataStruct**)subscriber->data;                           
        removePublisherId((*subData), pubData->publisherIdentificator);
        //maybe adding to the queue 1 message, like "publisher disconnected"
        subscriber = subscriber->next;
    }

    remove_entry(&(serverData->PublishersDictionary), &pubData->publisherIdentificator, compareID);
    remove_data(&(serverData->PublisherIdList), &pubData->publisherIdentificator, compareID);
    LeaveCriticalSection(&serverData->criticalSection);
}

//Remove a SubDataStruct from the ServerDataStruct
void removeSubscriber(ServerDataStruct* serverData, SubDataStruct* subData) {
    EnterCriticalSection(&serverData->criticalSection);

    ListNode* pubIDNode= (subData->subscribedPublishers).head;

    unsigned short id;
    unsigned short pubId;
    PubDataStruct* pubData;         
    id = subData->subIdentificator;

    while (pubIDNode) {
        pubId = *((unsigned short*)pubIDNode->data);
        get_value(&(serverData->PublishersDictionary), &pubId, &pubData, compareID);
        removeSubscriber(pubData, id);
        pubIDNode = pubIDNode->next;
    }
    
    remove_entry(&(serverData->SubscriberDictionary), &subData->subIdentificator, compareID);               
    remove_data(&(serverData->SubscriberIdList), &subData->subIdentificator, compareID);
    LeaveCriticalSection(&serverData->criticalSection);
}

bool makeSubscription(ServerDataStruct* serverData, unsigned short subId, unsigned short pubId)
{
    EnterCriticalSection(&serverData->criticalSection);

    PubDataStruct* pubData=NULL;
    SubDataStruct* subData=NULL;
    get_value(&(serverData->PublishersDictionary), &pubId, &pubData, compareID);
    get_value(&(serverData->SubscriberDictionary), &subId, &subData, compareID);

    if (pubData == NULL || subData == NULL) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }

    if (!addSubscriber(pubData, subId, subData)) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }

    addPublisherId(subData, pubId);
    LeaveCriticalSection(&serverData->criticalSection);
    return true;
}

bool makeUnsubscription(ServerDataStruct* serverData, unsigned short subId, unsigned short pubId)
{
    EnterCriticalSection(&serverData->criticalSection);

    PubDataStruct* pubData = NULL;
    SubDataStruct* subData = NULL;
    get_value(&(serverData->PublishersDictionary), &pubId, &pubData, compareID);
    get_value(&(serverData->SubscriberDictionary), &subId, &subData, compareID);

    if (pubData == NULL || subData == NULL) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }

    removeSubscriber(pubData, subId);
    removePublisherId(subData, pubId);
    LeaveCriticalSection(&serverData->criticalSection);

    return true;
}

bool changeMaxSubscribersOnPublisher(ServerDataStruct* serverData, unsigned short pubId, unsigned short maxSubscribers){
    EnterCriticalSection(&serverData->criticalSection);

    PubDataStruct* pubData = NULL;
    get_value(&(serverData->PublishersDictionary), &pubId, &pubData, compareID);

    if (pubData == NULL){
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }
    bool result=changeMaxSubscriber(pubData, maxSubscribers);
    LeaveCriticalSection(&serverData->criticalSection);
    return result;
}

void print_unsigned_short(void* data) {
    unsigned short* value = (unsigned short*)data;
    std::cout << *value << " ";
}

void print_dictionary_entry(void* key, void* value) {
    unsigned short* keyVal = (unsigned short*)key;
    PubDataStruct** pubData = (PubDataStruct**)value; // Adjust for SubDataStruct as needed
    std::cout << "Key: " << *keyVal << ", Publisher ID: " << (*pubData)->publisherIdentificator << std::endl;
}

void print_sub_dictionary_entry(void* key, void* value) {
    unsigned short* keyVal = (unsigned short*)key;
    SubDataStruct** pubData = (SubDataStruct**)value; // Adjust for SubDataStruct as needed
    std::cout << "Key: " << *keyVal << ", Subscriber ID: " << (*pubData)->subIdentificator << std::endl;
}

// Display function for ServerDataStruct
void displayServerData(const ServerDataStruct& serverData) {
    std::cout << "\nDisplaying Server Data:" << std::endl;

    std::cout << "Publisher IDs: ";
    display_list(&(serverData.PublisherIdList), print_unsigned_short);

    std::cout << "Subscriber IDs: ";
    display_list(&(serverData.SubscriberIdList), print_unsigned_short);

    std::cout << "\nPublishers Dictionary:" << std::endl;
    display_dictionary(&(serverData.PublishersDictionary), print_dictionary_entry);

    std::cout << "\nSubscribers Dictionary:" << std::endl;
    display_dictionary(&(serverData.SubscriberDictionary), print_sub_dictionary_entry);

    std::cout << "\nSockets and Threads Information:" << std::endl;
    std::cout << "Publisher Listener SOCKET: " << serverData.publiserListener << std::endl;
    std::cout << "Subscriber Listener SOCKET: " << serverData.subscriberListener << std::endl;
    std::cout << "Publisher Handler Thread HANDLE: " << serverData.publisherHandlerThread << std::endl;
    std::cout << "Subscriber Handler Thread HANDLE: " << serverData.subscriberHandlerThread << std::endl;
}