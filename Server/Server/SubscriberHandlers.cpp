#include "SubscriberHandlers.h"
#include <stdio.h>

std::atomic<bool> running(true);  // To control the termination of the subscriber loop


#pragma region CommandsMethods

void getPublishers(TaskSubData* taskData) {
    EnterCriticalSection(&taskData->serverData->criticalSection);
    List publisherIdList = (List)taskData->serverData->PublisherIdList;
    ListNode* current = publisherIdList.head;
    LeaveCriticalSection(&taskData->serverData->criticalSection);
    
    std::string publishersToSend;
    int i = 1;
    while (current) {
        unsigned short* id = (unsigned short*)current->data;
        publishersToSend += "Publisher " + std::to_string(i) + " id: " + std::to_string(*id) + "\n";
        current = current->next;
        ++i;
    }
    sendMessage(taskData->socket, publishersToSend.c_str(), publishersToSend.size());
}
        void printsubList(void* data) {
            SubDataStruct* subData = (SubDataStruct*)data;  // Cast the void* to SubDataStruct*
            if (subData) {
                // Print the subIdentificator for the current subscriber
                std::cout << "Subscriber ID: " << subData->subIdentificator << std::endl;
                std::cout << "Sockdet ID: " << subData->socket << std::endl;
            }
        }
        void print_unsigned_shorta(void* data) {
    unsigned short* value = (unsigned short*)data;
    std::cout << *value << " ";
}
void subscribeToPublisher(TaskSubData* taskData, SubDataStruct* subData, unsigned short publisherId) {
    if (!taskData || !subData) {
        std::cerr << "Invalid TaskData or SubDataStruct pointer provided." << std::endl;
        return;
    }

    PubDataStruct* publisherToSub = nullptr;

    // Ensure thread-safety with critical section
    EnterCriticalSection(&taskData->serverData->criticalSection);
    bool publisherExists = get_value(&taskData->serverData->PublishersDictionary, &publisherId, &publisherToSub, comparePublisherID);
    LeaveCriticalSection(&taskData->serverData->criticalSection);

    if (!publisherExists) {
        std::cerr << "Publisher with ID " << publisherId << " does not exist." << std::endl;
        std::string error_message = "Could not subscribe to publisher with Id: " + std::to_string(publisherId);
        sendMessage(taskData->socket, error_message.c_str(), error_message.size());
        return;
    }
    else {
       
        push_front_by_pointer(&publisherToSub->subscribersList, subData);

       
       
        push_front(&subData->subscribedPublishers, &publisherId);
        

        std::string success_message = "Subscribed successfully to publisher with Id: " + std::to_string(publisherId);
        sendMessage(taskData->socket, success_message.c_str(), success_message.size());
    }
}


        bool compareSubDataStructbyId(void* sub1, void* sub2) {
            SubDataStruct** s1 = (SubDataStruct**)sub1;
            SubDataStruct* s2 = (SubDataStruct*)sub2;

            if ((*s1)->subIdentificator != s2->subIdentificator) return false;
            return true;
            
        }

        //UNSUBSCRIBE -----------------------------------------------------
        void unsubscribeFromPublisher(TaskSubData* taskData, SubDataStruct* subData, unsigned short publisherId) {
            if (!taskData || !subData) {
                std::cerr << "Invalid TaskData or SubDataStruct pointer provided." << std::endl;
                return;
            }
           // std::cout << "a1as 1" << std::endl;
            PubDataStruct* publisherToSub = nullptr;

            // Ensure thread-safety with critical section
            EnterCriticalSection(&taskData->serverData->criticalSection);
            bool publisherExists = get_value(&taskData->serverData->PublishersDictionary, &publisherId, &publisherToSub, comparePublisherID);
            LeaveCriticalSection(&taskData->serverData->criticalSection);
           // std::cout << "a1as 2" << std::endl;
            if (!publisherExists) {
                std::cerr << "Publisher with ID " << publisherId << " does not exist." << std::endl;
                std::string error_message = "Could not unsubscribe from publisher with Id: " + std::to_string(publisherId);
                sendMessage(taskData->socket, error_message.c_str(), error_message.size());
                //std::cout << "a1as 3" << std::endl;
                return;
            }
            else {
                if (is_empty(&publisherToSub->subscribersList)) {
                    std::cout << "list is empty 1" << std::endl;
                }
                else {
                    std::cout << "not list is empty 1" << std::endl;

                }


              //  std::cout << "a1as 4" << std::endl;
                //remove_data(&publisherToSub->subscribersList, subData, compareSubDataStructbyId);
                if (is_empty(&publisherToSub->subscribersList)) {
                    std::cout << "list is empty 2"<<std::endl;
                }
                else {
                    std::cout << "not list is not empty 2"<<std::endl;

                }
               // std::cout << "a1as 5" << std::endl;
               // std::cout << "beforremoving " << std::endl;
               // display_list(&subData->subscribedPublishers, printsubList);
                unsigned short a = *(&publisherId);
                remove_data(&subData->subscribedPublishers, &publisherId, comparePublisherID);
                display_list(&subData->subscribedPublishers, print_unsigned_shorta);
                //printf("kek1: %u", a);

                removePublisherId(subData, publisherId);
               // std::cout << "after removing " << std::endl;
                display_list(&subData->subscribedPublishers, printsubList);
               // std::cout << "a1as 6" << std::endl;
                std::string success_message = "Unsubscribed successfully from publisher with Id: " + std::to_string(publisherId);
                sendMessage(taskData->socket, success_message.c_str(), success_message.size());
               // std::cout << "a1as 7" << std::endl;
            }
        }
#pragma endregion



void handleSubscriberCommand(const char* command, TaskSubData* taskData, SubDataStruct* subData) {
    std::string response;

    if (strncmp(command, "GETPUBLISHERS", 13) == 0) {
        getPublishers(taskData);
    }
    else if (strncmp(command, "SUBSCRIBE", 9) == 0) {
        unsigned short publisherId = atoi(command + 10); 
        subscribeToPublisher(taskData, subData, publisherId);
    }
    else if (strncmp(command, "UNSUBSCRIBE", 11) == 0) {
       
        unsigned short publisherId = atoi(command + 12); 
            unsubscribeFromPublisher(taskData, subData, publisherId);
    }
    else {
        std::string error_message = "Unknown command";
        sendMessage(subData->socket, error_message.c_str(), error_message.length());
    }

}

// Subscriber Handler function that runs in a separate thread
void subscriberHandler(void* arg) {

    char* messageToReceive;
    unsigned short subIdentificator;
    TaskSubData taskData = *((TaskSubData*)arg);
    SubDataStruct* subData;
    
#pragma region setup


    messageToReceive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);
    if (messageToReceive == NULL) {
        std::cout << "Can't allocate a message buffer for the new incoming Subscriber connection" << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }

    memset(messageToReceive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

    int bytesReceived = recv(taskData.socket, messageToReceive, DEFAULT_MESSAGE_SIZE - 1, 0);

    if (bytesReceived < 2 && bytesReceived > 0) {
        std::cout << "The Subscriber sent not enough data for the initialization process" << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }

    else if (bytesReceived == 0) {
        std::cout << "The Subscriber closed the connection at the initialization phase" << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }

    else if (bytesReceived < 0) {
        int error = WSAGetLastError();
        if (error == WSAETIMEDOUT) {
            std::cout << "The Subscriber didn't send the init message, timeout happened" << std::endl;
        }
        else {
            std::cout << "Error occurred during Subscriber initialization, WSAError: " << error << std::endl;
        }
        closesocket(taskData.socket);
        free(arg);
        return;
    }
    memset(messageToReceive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);
#pragma endregion
 
#pragma region IDRecieveRegion
    // Receive the binary data
    bytesReceived = recv(taskData.socket, messageToReceive, sizeof(unsigned short), 0);

    if (bytesReceived > 0) {
        messageToReceive[bytesReceived] = '\0'; // Null-terminate the string
        std::string receivedString(messageToReceive);

        // Convert the string back to an unsigned short
        subIdentificator = stoi(receivedString);
        std::cout << "Joined subscriber with Id: " << subIdentificator << std::endl;
    }
    else {
        std::cerr << "Error: Failed to receive data or connection closed." << std::endl;
    }
#pragma endregion 
    
    subData = (SubDataStruct*)malloc(sizeof(SubDataStruct));
    if (subData == NULL) {
        std::cout << "Can't allocate memory for Subscriber Data Struct for id:" << subIdentificator << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }
    

    initializeSubDataStruct(subData, subIdentificator, taskData.socket);
    
    // Add the subscriber to the server's dictionary
    if (!addSubscriber(taskData.serverData, subData)) {
        std::cout << "Failed to add Subscriber to the server" << std::endl;
        std::string error_str = "Subscriber with this id already exists";
        sendMessage(taskData.socket, error_str.c_str(), error_str.size());
        cleanupSubDataStruct(subData);
        closesocket(taskData.socket);
        free(arg);
        return;
    }
        //const char* command = getMessage(subData);
    if (!enableNoneBlockingMode(taskData.socket)) {
        std::cout << "Non-blocking mode setup failed for client socket." << std::endl;
        return;
    }

    // Main loop to receive and handle messages
    while (true) {
        //recieves command from subscriber (string with command and value)
        memset(messageToReceive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);
        bytesReceived = recv(taskData.socket, messageToReceive, DEFAULT_MESSAGE_SIZE - 1, 0);
        if (bytesReceived > 0) {
            std::cout << messageToReceive << std::endl;
            handleSubscriberCommand(messageToReceive, &taskData, subData);
        }
        else {

            dequeueMessage(subData);
        }
       
        Sleep(1000);
    }

    cleanupSubDataStruct(subData);
    closesocket(taskData.socket);
    free(arg);
    
}

DWORD WINAPI subscriberRequestHandler(LPVOID lpParam) {
    TaskSubData* taskData;
    sockaddr_in clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    ServerDataStruct* serverData = (ServerDataStruct*)lpParam;
    
    // Set up listener socket for incoming Subscriber connections
    serverData->subscriberListener = setupListenerSocket(DEFAULT_SUBSCRIBER_PORT);
    if (serverData->subscriberListener == INVALID_SOCKET) {
        std::cout << "Invalid socket for Subscriber Listener" << std::endl;
        closesocket(serverData->publiserListener);
        return 0;
    }

    while (true) {
        SOCKET clientSocket = accept(serverData->subscriberListener, (SOCKADDR*)&clientAddr, &clientAddrSize);
        
        if (clientSocket == INVALID_SOCKET) {
            int error = WSAGetLastError();
            if (error == WSAEINTR) {
                std::cout << "Subscriber Listener socket closed" << std::endl;
                closesocket(clientSocket);
                break;
            }
            else {
                std::cout << "Error occurred while accepting Subscriber: " << error << std::endl;
                continue;
            }
        }
        
        
        
        if (get_running_threads(&(serverData->SubHandlerThreadPool)) == MAX_SUBSCRIBER_NUM) {
            //saljemo odgovarajuci errorCode
            unsigned short err_server_full = ERR_SERVER_FULL;
            err_server_full = htons(err_server_full);
            std::cout << "No more space for subscribers in the server" << std::endl;
            sendMessage(clientSocket, (const char*)&err_server_full, sizeof(unsigned short));
            closesocket(clientSocket);
            continue;
        }

        taskData = (TaskSubData*)malloc(sizeof(TaskSubData));
        if (taskData == NULL) {
            std::cout << "Failed to allocate memory for taskData" << std::endl;
            closesocket(clientSocket);
            continue;
        }
        //std::cout<< clientAddr << std::endl;
        taskData->serverData = serverData;
        taskData->socket = clientSocket;
        
        // Add to ThreadPool for handling the new subscriber connection
        enqueue_task(&serverData->SubHandlerThreadPool, subscriberHandler, taskData);
    }

 
    return 0;
}
//verry similiar to the publisher

//SubscriberRequestHandler(Dic SubDictionary)
//accepting the sub requests, creating a new thread for that
//here we use the subThreadPool

//SubscriberHandler(socket, dic subdictionary)

//executing the init messages, checking if PubID does exists, also does have any place for subscriber
//if everything okey then we go inside a while(true): here we checking shouldCloseConnection, then sleeping on a sempahore, and also
//checking if we got something to send out.

