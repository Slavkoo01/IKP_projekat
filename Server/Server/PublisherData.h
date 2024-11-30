#ifndef PUBLISHERDATA_H
#define PUBLISHERDATA_H

#include "SubscriberData.h"
#include <Dictionary.h>
#include <List.h>

typedef struct PubDataStruct {
    int maxSubscribers;                                         // Max number of subscribers
    int currentSubscribers;                                     // Current number of subscribers
    unsigned short publisherIdentificator;
    CRITICAL_SECTION criticalSection;                           // Mutex for consistency of the max/current numbers and array
    List subscribersList;                                       //Saving the pointers to the subscribers
    SOCKET* socket;                                             //At closing the app we can from another method to close the socket, then the thread will be closed too
} PubDataStruct;                                                //bcs the publisherHandlerThread will get iResult<0


void initializePubDataStruct(PubDataStruct* pubData,unsigned short publisherId, int maxSubscribers, SOCKET* socket);
void cleanupPubDataStruct(PubDataStruct* pubData);
bool addSubscriber(PubDataStruct* pubData, int subscriberId, SubDataStruct* subData);
void removeSubscriber(PubDataStruct* pubData, int subscriberId);
void addMessageToSubscriberQueue(PubDataStruct* pubData, int subscriberId, const char* message);
int getCurrentSubscribers(PubDataStruct* pubData);
bool hasSubscribers(PubDataStruct* pubData);

#endif