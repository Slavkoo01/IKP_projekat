#include "SubscriberHandlers.h"

// To control the termination of the subscriber loop
std::atomic<bool> running(true);  

bool compareSubDataStructbyId(void* sub1, void* sub2) {
    SubDataStruct* s1 = (SubDataStruct*)sub1;
    SubDataStruct* s2 = (SubDataStruct*)sub2;
    return s1->subIdentificator == s2->subIdentificator;
}

//GETPUBLISHERS
void getPublishers(TaskSubData* taskData) {
    EnterCriticalSection(&taskData->serverData->criticalSection);
    List publisherIdList = (List)taskData->serverData->PublisherIdList;
    ListNode* current = publisherIdList.head;

    std::string publishersToSend;
    int i = 1;
    while (current) {
        unsigned short* id = (unsigned short*)current->data;
        publishersToSend += "Publisher " + std::to_string(i) + " id: " + std::to_string(*id) + "\n";
        current = current->next;
        ++i;
    }

    LeaveCriticalSection(&taskData->serverData->criticalSection);
    sendMessage(taskData->socket, publishersToSend.c_str(),(int)publishersToSend.size());
}

//SUBSCRIBE
void subscribeToPublisher(TaskSubData* taskData, SubDataStruct* subData, unsigned short publisherId) {
    if (!taskData || !subData) {
        std::cerr << "Invalid TaskData or SubDataStruct pointer provided." << std::endl;
        return;
    }

    if (!makeSubscription(taskData->serverData, subData->subIdentificator, publisherId)) {
        std::cerr << "Publisher with ID " << publisherId << " does not exist." << std::endl;
        std::string error_message = "Could not subscribe to publisher with Id: " + std::to_string(publisherId);
        sendMessage(taskData->socket, error_message.c_str(), (int)error_message.size());
        return;
    }

    std::string success_message = "Subscribed successfully to publisher with Id: " + std::to_string(publisherId);
    sendMessage(taskData->socket, success_message.c_str(), (int)success_message.size());
}

//UNSUBSCRIBE
void unsubscribeFromPublisher(TaskSubData* taskData, SubDataStruct* subData, unsigned short publisherId) {
    if (!taskData || !subData) {
        std::cerr << "Invalid TaskData or SubDataStruct pointer provided." << std::endl;
        return;
    }

    if (!makeUnsubscription(taskData->serverData, subData->subIdentificator, publisherId)) {
        std::cerr << "Cant unsubscriber from: " << publisherId << std::endl;
        std::string error_message = "Could not unsubscribe from publisher with Id: " + std::to_string(publisherId);
        sendMessage(taskData->socket, error_message.c_str(), (int)error_message.size());
        return;
    }

    std::string success_message = "Unsubscribed successfully from publisher with Id: " + std::to_string(publisherId);
    sendMessage(taskData->socket, success_message.c_str(), (int)success_message.size());
}

//Parsing and handling the incomming commands from the subscriber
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
        sendMessage(subData->socket, error_message.c_str(), (int)error_message.length());
    }
}

void subscriberHandler(void* arg) {

    SubDataStruct* subData;
    int timeoutMs = SOCKET_TIMEOUT;
    unsigned short subIdentificator;
    TaskSubData taskData = *((TaskSubData*)arg);
    char* messageToReceive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);
    char* messageToSend=NULL;

    if (messageToReceive == NULL) {
        std::cout << "Can't allocate a message buffer for the new incoming Subscriber connection" << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }

    memset(messageToReceive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

    //Set timeout for reciving the pubID
    if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs)) == SOCKET_ERROR) {
        std::cout << "Can't set up the new incoming Subscrbier conneciton socket to have a timeout" << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }

    //Reciving the INIT command
    int bytesReceived = recv(taskData.socket, messageToReceive, 4 , 0);

    if (bytesReceived < 4 && bytesReceived > 0) {
        std::cout << "The Subscriber sent not enough data for the initialization process\n" << std::endl;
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
            closesocket(taskData.socket);
            free(arg);
            return;
        }
        else {
            std::cout << "Some kind of error happened at the Subscriber initialization, WsaError: " << error << std::endl;
            closesocket(taskData.socket);
            free(arg);
            return;
        }
    }

    memset(messageToReceive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

    //Reciving the subscriberID
    bytesReceived = recv(taskData.socket, messageToReceive, sizeof(char[16]), 0);           //////!!!!!!!!!!!!!!!!!!!!!!!

    if (bytesReceived > 0) {
        messageToReceive[bytesReceived] = '\0'; 
        std::string receivedString(messageToReceive);
        subIdentificator = stoi(receivedString);
        std::cout << "Joined subscriber with Id: " << subIdentificator << std::endl;
    }
    else {
        int error = WSAGetLastError();
        if (error == WSAETIMEDOUT) {
            std::cout << "The Subscriber didn't send the init message, timeout happened" << std::endl;
            closesocket(taskData.socket);
            free(arg);
            return;
        }
        else {
            std::cout << "Some kind of error happened at the Subscriber initialization, WsaError: " << error << std::endl;
            closesocket(taskData.socket);
            free(arg);
            return;
        }
    }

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
        sendMessage(taskData.socket, error_str.c_str(), (int)error_str.size());
        cleanupSubDataStruct(subData);
        closesocket(taskData.socket);
        free(arg);
        return;
    }

    unsigned long noTimeout = 0;

    //back to no timeout
    if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&noTimeout, sizeof(noTimeout)) == SOCKET_ERROR) {
        std::cout << "Failed to remove the timeout from the Subscriber socket, subID:" << subIdentificator << std::endl;
        removeSubscriber(taskData.serverData, subData);
        closesocket(taskData.socket);
        cleanupSubDataStruct(subData);
        free(subData);
        free(arg);
        return;
    }

    std::string success_str = "You successfully became a subscriber!";
    sendMessage(taskData.socket, success_str.c_str(), (int)success_str.size());

    if (!enableNoneBlockingMode(taskData.socket)) {
        std::cout << "Non-blocking mode setup failed for client socket." << std::endl;
        return;
    }

    //loop to receive and handle messages from the subscriber
    while (true) {

        memset(messageToReceive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

        bytesReceived = recv(taskData.socket, messageToReceive, DEFAULT_MESSAGE_SIZE , 0);

        if (bytesReceived > 0) {
            std::cout << messageToReceive << std::endl;
            handleSubscriberCommand(messageToReceive, &taskData, subData);
        }
        else if (bytesReceived == 0) {
            //Connection closed gracefully
            std::cout << "Connection closed with the subscriber ID:" << subIdentificator << std::endl;
            break;
        }
        else {

            int err = WSAGetLastError();

            if (err == WSAEWOULDBLOCK || err == WSAEINTR) {     //not actual errors

                messageToSend = getMessage(subData);
            
                if (messageToSend != NULL) {

                    if (!sendMessage(subData->socket, (const char*)messageToSend, DEFAULT_MESSAGE_SIZE)) {
                        break;
                    }
                    dequeueMessage(subData);
                }
            }
            else {
                std::cout << "Error happened on the connection  with the subscriber ID:" << subIdentificator << std::endl;
                break;
            }
        }

        Sleep(300);
    }

    removeSubscriber(taskData.serverData, subData);
    closesocket(taskData.socket);
    cleanupSubDataStruct(subData);
    free(arg);
    free(messageToReceive);
    free(subData);
}

//SubscrbierRequestHandler, accepting the incoming subscriber connection requests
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
                std::cout << "Socket for the Subscriber Listener got closed" << std::endl;
                closesocket(clientSocket);
                break;
            }
            else {
                std::cout << "Error occurred while accepting Subscriber: " << error << std::endl;
                continue;
            }
        }

        if (get_running_threads(&(serverData->SubHandlerThreadPool)) == MAX_SUBSCRIBER_NUM) {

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

        taskData->serverData = serverData;
        taskData->socket = clientSocket;

        enqueue_task(&serverData->SubHandlerThreadPool, subscriberHandler, taskData);
    }

    return 0;
}