#include "SubscriberHandlers.h"

#include <atomic>

std::atomic<bool> running(true);  // To control the termination of the subscriber loop

void handleSubscriberCommand(const char* command, SubDataStruct* subData) {
    std::string response;

    if (strncmp(command, "GETPUBLISHERS", 13) == 0) {
        // Assume `getPublishersList()` generates a list of publishers as a string
        response = getPublishersList();
    }
    else if (strncmp(command, "SUBSCRIBE", 9) == 0) {
        unsigned short publisherId = atoi(command + 10); // Parse the publisher ID
        if (subscribeToPublisher(subData, publisherId)) {
            response = "Subscribed successfully to Publisher " + std::to_string(publisherId);
        }
        else {
            response = "Failed to subscribe to Publisher " + std::to_string(publisherId);
        }
    }
    else if (strncmp(command, "UNSUBSCRIBE", 11) == 0) {
        unsigned short publisherId = atoi(command + 12); // Parse the publisher ID
        if (unsubscribeFromPublisher(subData, publisherId)) {
            response = "Unsubscribed successfully from Publisher " + std::to_string(publisherId);
        }
        else {
            response = "Failed to unsubscribe from Publisher " + std::to_string(publisherId);
        }
    }
    else {
        response = "Unknown command.";
    }

    // Send the response to the subscriber
    sendMessage(subData->socket, response.c_str(), response.length());
}

// Subscriber Handler function that runs in a separate thread
void subscriberHandler(void* arg) {
    
    char* messageToReceive;
    int timeoutMs = SOCKET_TIMEOUT;
    unsigned short subIdentificator;
    TaskSubData taskData = *((TaskSubData*)arg);
    SubDataStruct* subData;

    messageToReceive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);
    if (messageToReceive == NULL) {
        std::cout << "Can't allocate a message buffer for the new incoming Subscriber connection" << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }

    memset(messageToReceive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

    if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs)) == SOCKET_ERROR) {
        std::cout << "Can't set up the new incoming Subscriber connection socket to have a timeout" << std::endl;
        closesocket(taskData.socket);
        free(arg);
        return;
    }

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

    
    bytesReceived = recv(taskData.socket, messageToReceive, DEFAULT_MESSAGE_SIZE - 1, 0);
    subIdentificator = *(char*)messageToReceive;
    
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
        cleanupSubDataStruct(subData);
        closesocket(taskData.socket);
        free(arg);
        return;
    }
    std::cout <<" Joined subscriber with Id:" + subIdentificator << std::endl;
    
    // Main loop to receive and handle messages
    while (true) {
        const char* command = getMessage(subData);
        if (command) {
            handleSubscriberCommand(command, subData);
            dequeueMessage(subData);
        }
        Sleep(100);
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

