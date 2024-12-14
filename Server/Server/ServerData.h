#pragma once

#include "PublisherData.h"
#include <ThreadPool.h>
#include <windows.h>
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
    
    SOCKET subPubListener;
    SOCKET acceptedSubPub;
    
    HANDLE subPubHandlerThread;
    HANDLE publisherHandlerThread;
    HANDLE subscriberHandlerThread;
    CRITICAL_SECTION criticalSection;           
} ServerDataStruct;


bool compareID(void* sub1, void* sub2);
void initializeServerDataStruct(ServerDataStruct* serverData, DWORD(WINAPI* pubReqHandler)(LPVOID), DWORD(WINAPI* subReqHandler)(LPVOID), DWORD(WINAPI* subPubManager)(LPVOID));
void cleanuUpServerDataStruct(ServerDataStruct* serverData);
bool addPublisher(ServerDataStruct* serverData, PubDataStruct* pubDataStruct);
bool addSubscriber(ServerDataStruct* serverData, SubDataStruct* subDataStruct);
void removePublisher(ServerDataStruct* serverData, PubDataStruct* pubData);
void removeSubscriber(ServerDataStruct* serverData, SubDataStruct* subData);
bool makeSubscription(ServerDataStruct* serverData, unsigned short subId, unsigned short pubId);
bool makeUnsubscription(ServerDataStruct* serverData, unsigned short subId, unsigned short pubId);
bool changeMaxSubscribersOnPublisher(ServerDataStruct* serverData, unsigned short pubId, unsigned short maxSubscribers);
void displayServerData(const ServerDataStruct& serverData);