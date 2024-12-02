#ifndef SERVERDATA_H
#define SERVERDATA_H

#include <Socket.h>
#include <ThreadPool.h>
#include "PublisherData.h"

#define THREADPOOL_SIZE 20

typedef struct ServerDataStruct {

    List PublisherIdList;
    List SubscriberIdList;
    Dictionary PublishersDictionary;
    Dictionary SubscriberDictionary;
    ThreadPool PubHandlerThreadPool;
    ThreadPool SubHandlerThreadPool;

    SOCKET publiserListener;
    SOCKET subscriberListener;
    HANDLE publisherHandlerThread;
    HANDLE subscriberHandlerThread;
    CRITICAL_SECTION criticalSection;           
} ServerDataStruct;

void initializeServerDataStruct(ServerDataStruct* serverData, DWORD (WINAPI* pubReqHandler)(LPVOID));
void cleanuUpServerDataStruct(ServerDataStruct* serverData);
bool addPublisher(ServerDataStruct* serverData, PubDataStruct* pubDataStruct);
bool addSubscriber(ServerDataStruct* serverData, SubDataStruct* subDataStruct);
void removePublisher(ServerDataStruct* serverData, unsigned short publisherID);
void removeSubscriber(ServerDataStruct* serverData, unsigned short subscriberID);

#endif
