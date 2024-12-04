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

//inace ove metode ovde pozivamo i od sub/pub handlerima, ali kod subPubManager ce koristiti samo ove metode, jos mozda subPubManager imace jos neke dodatne stvari, kao dodavanje ID ....


//adding param:, DWORD(WINAPI* subReqHandler)(LPVOID))
void initializeServerDataStruct(ServerDataStruct* serverData, DWORD(WINAPI* pubReqHandler)(LPVOID)){


    //Inicializujemo Dictionary, gde PubData/SubData mozemo da sacuvamo
    initialize_dictionary(&(serverData->PublishersDictionary), sizeof(unsigned short), sizeof(PubDataStruct*));
    initialize_dictionary(&(serverData->SubscriberDictionary), sizeof(unsigned short), sizeof(SubDataStruct*));

    //takodje liste gde sacuvamo id-ove, da bi smo znali koji ID imamo za pub a koji za sub.
    initialize_list(&(serverData->PublisherIdList), sizeof(unsigned short));
    initialize_list(&(serverData->SubscriberIdList), sizeof(unsigned short));

    //threadPoolovi, koji koriste publisherRequestHandler/subscrbierRequestHandler funkcija
    //jer kad oni dobijaju konnekciju i imamo mesto na serveru (tj da imamo slobodan thread u threadpool,
    //jer npr SizeOfPublisherPool je max broj Publishera i ako jos imamo thread, onda pokrenemo taj thread da bavi 
    //sa razmenom init message, pa posle toga i da dobijemo messageovi
    initialize_pool(&(serverData->PubHandlerThreadPool), THREADPOOL_SIZE);
    initialize_pool(&(serverData->SubHandlerThreadPool), THREADPOOL_SIZE);
 
    
    InitializeCriticalSection(&serverData->criticalSection);

    //ovde upravo napravimo i pokrenemo Thread koji prihvati zahteve da neko da postane publisher


    //pogledaj PublisherHandlers.h PublisherRequestHandler je taj param stigne do ovoga
    serverData->publisherHandlerThread= CreateThread(NULL, 0, pubReqHandler, (void*)serverData, 0, NULL);


    //TODO za subscriber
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

    //ako je taj kljuc u dictionary vec zauzet, to znaci da imamo duplikate identificatora, pa rezultat je false
    if (contains_value(&(serverData->PublishersDictionary), &pubDataStruct->publisherIdentificator, comparePublisherID)) {
        LeaveCriticalSection(&serverData->criticalSection);
        return false;
    }

    //ako nije zauzet taj kljuc onda pubDataStruct koji smo kreirali u publisherHandler-u mozemo da dodamo u dictionary za publisheri
    add_entry(&(serverData->PublishersDictionary), &pubDataStruct->publisherIdentificator, &pubDataStruct);
    //takodje mozemo da sacuvamo i identificator za publisher
    push_front(&(serverData->PublisherIdList), &(pubDataStruct->publisherIdentificator));

    //jeste malo je glupo da sacuvamo na 2 mesta, ali po default iz dictionary ne mozemo znati gde nalazi nesto (tj koji kljuc koristimo)
    //pa zbog toga u listu moramo takodje da sacuvmao to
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

void removePublisher(ServerDataStruct* serverData, PubDataStruct* pubData) {
    EnterCriticalSection(&serverData->criticalSection);

    //pristupimo svaki pokazivac (tj subData) koji imamo ovde
    ListNode* Publisher = (pubData->subscribersList).head;

    SubDataStruct* subData;

    while (Publisher) {                    
        subData = ((SubDataStruct*)Publisher->data);

        //ovako u subDataStruct obrisemo publisher ID koji trenutno zatvaramo
        //  
        removePublisherId(subData, pubData->publisherIdentificator);
        Publisher = Publisher->next;                                
    }
    //naravno i iz dict i lista obrisemo publisher
    remove_entry(&(serverData->PublishersDictionary), &pubData->publisherIdentificator, comparePublisherID);
    remove_data(&(serverData->PublisherIdList), &pubData->publisherIdentificator, comparePublisherID);
    LeaveCriticalSection(&serverData->criticalSection);
}

void removeSubscriber(ServerDataStruct* serverData, SubDataStruct* subData) {
    EnterCriticalSection(&serverData->criticalSection);

    //subData->publisherIDList, pa pomocu svakog pubID pristupimo pubDictionary
    //getvalue iz pubDictionary i obrisemo pokazivac na subData u pubDataStructurima(pomocu removeSubscriber)
    //
    //pa obrisemo i iz dict+list
    remove_entry(&(serverData->SubscriberDictionary), &subData->subscriberIdentificator, comparePublisherID);
    remove_data(&(serverData->SubscriberIdList), &subData->subscriberIdentificator, comparePublisherID);
    LeaveCriticalSection(&serverData->criticalSection);
}
