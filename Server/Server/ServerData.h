#pragma once

#include "PublisherData.h"

#include <ThreadPool.h>
#include <iostream>
#include <string>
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

void initializeServerDataStruct(ServerDataStruct* serverData, DWORD (WINAPI* pubReqHandler)(LPVOID), DWORD(WINAPI* subReqHandler)(LPVOID));
void cleanuUpServerDataStruct(ServerDataStruct* serverData);
bool addPublisher(ServerDataStruct* serverData, PubDataStruct* pubDataStruct);
bool addSubscriber(ServerDataStruct* serverData, SubDataStruct* subDataStruct);
void removePublisher(ServerDataStruct* serverData, PubDataStruct* pubData);
void removeSubscriber(ServerDataStruct* serverData, SubDataStruct* subData);
void displayServerData(const ServerDataStruct& serverData);
