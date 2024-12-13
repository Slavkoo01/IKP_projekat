#pragma once

#include <Socket.h>
#include <Queue.h>
#include <Windows.h> 
#include <List.h>

typedef struct SubDataStruct {
    Queue messageQueue;                             //Queue to hold messages for sending
    HANDLE semaphore;                               //Semaphore to block the thread if there is no more message
    unsigned short subIdentificator;                //Identificator for the subscriber
    CRITICAL_SECTION criticalSection;               //Critical section
    List subscribedPublishers;                      //publisherID's to know when to close the thread (element type:unsigned short)    
    SOCKET socket;
}SubDataStruct;
                                                                                             
void initializeSubDataStruct(SubDataStruct* subData, unsigned short subIdentificator, SOCKET socket);
void cleanupSubDataStruct(SubDataStruct* subData);
void pushMessage(SubDataStruct* subData, const char* message);
char* getMessage(SubDataStruct* subData);
void dequeueMessage(SubDataStruct* subData);
bool shouldCloseConnection(SubDataStruct* subData);
void addPublisherId(SubDataStruct* subData,unsigned short publisherId);    
void removePublisherId(SubDataStruct* subData,unsigned short publisherId);     