#pragma once

#include "SubscriberData.h"
#include <Dictionary.h>

typedef struct PubDataStruct{
    unsigned short maxSubscribers;              // Max number of subscribers
    unsigned short publisherIdentificator;      //Identificator for the publisher
    CRITICAL_SECTION criticalSection;           //Critical section for consistency 
    List subscribersList;  //SubDataStruct      //List of pointers to the subscribers  
    SOCKET socket;                              //At closing the app we can from another method to close the socket, then the thread will be closed too
}PubDataStruct;                                 //bcs the publisherHandlerThread will get error when we closing that socket from the main

void initializePubDataStruct(PubDataStruct* pubData,unsigned short publisherId, unsigned short maxSubscribers, SOCKET socket);
void cleanupPubDataStruct(PubDataStruct* pubData);
bool addSubscriber(PubDataStruct* pubData, unsigned short subscriberId, SubDataStruct* subData);
void removeSubscriber(PubDataStruct* pubData, unsigned short subscriberId);
void addMessageToSubscriberQueue(PubDataStruct* pubData, const char* message);
unsigned short getCurrentSubscribers(PubDataStruct* pubData);
bool changeMaxSubscriber(PubDataStruct* pubData, unsigned short maxSubscribers);