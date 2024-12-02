#ifndef SUBSCRIBERDATA_H
#define SUBSCRIBERDATA_H

#include <Socket.h>
#include <Queue.h>
#include <Windows.h> 
#include <List.h>

struct SubDataStruct {
    Queue messageQueue;                             //Queue to hold messages for sending
    HANDLE semaphore;                               //Semaphore to block the thread if there is no more message
    unsigned short subscriberIdentificator = 0;     //Identificator for the subscriber
    CRITICAL_SECTION criticalSection;               //Critical section
    List subscribedPublishers;                      //publisherID's to know when to close the thread
};                                                  
                                                                                             
void initializeSubDataStruct(SubDataStruct* subData);  
void cleanupSubDataStruct(SubDataStruct* subData);
void pushMessage(SubDataStruct* subData, const char* message);
const char* getMessage(SubDataStruct* subData);
void dequeueMessage(SubDataStruct* subData);
bool shouldCloseConnection(SubDataStruct* subData);
void addPublisherId(SubDataStruct* subData,unsigned short publisherId);    
void removePublisherId(SubDataStruct* subData,unsigned short publisherId);     

#endif