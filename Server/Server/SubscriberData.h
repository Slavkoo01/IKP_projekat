#ifndef SUBSCRIBERDATA_H
#define SUBSCRIBERDATA_H

#include <Socket.h>
#include <Queue.h>
#include <Windows.h> 
#include <List.h>

struct SubDataStruct {
    Queue messageQueue;                             // Queue to hold messages for sending
    HANDLE semaphore;                               // Semaphore to block the thread if there is no more message
    int subscriptionCount = 0;                      // Counter for the number of active subscriptions
    unsigned short subscriberIdentificator = 0;     //Identificator for the subscriber
    CRITICAL_SECTION criticalSection;               // Critical section for protecting the counter and the queue
    List publisherWeSubscribed;                     // to have a list, and like that we can remove our pointer from the publishers before cleanup
};                                                  //we can access that list inside the subThreadHandler/ the subpubManager
                                                    //also removeing id when the publisher loses connection
                                                
void initializeSubDataStruct(SubDataStruct* subData);  
void cleanupSubDataStruct(SubDataStruct* subData);
void pushMessage(SubDataStruct* subData, const char* message);
const char* getMessage(SubDataStruct* subData);
void dequeueMessage(SubDataStruct* subData);
void incrementSubscription(SubDataStruct* subData);
void decrementSubscription(SubDataStruct* subData);
bool shouldCloseConnection(SubDataStruct* subData);
void addPublisherId(SubDataStruct* subData,unsigned short publisherId);        //those methods for adding publihserID's
void removePublisherId(SubDataStruct* subData,unsigned short publisherId);     //will be used when we unsubscribe from a publisher (subpubManager,the sub process, or connection error)

#endif