#include "SubscriberHelpers.h"

// Function to receive messages asynchronously from the server
void receiveMessages() {
    char buffer[DEFAULT_MESSAGE_SIZE];

    while (isRunning) {
        int bytesReceived = recv(clientSocket, buffer, DEFAULT_MESSAGE_SIZE , 0);

        if (bytesReceived == DEFAULT_MESSAGE_SIZE) {
            bytesReceived--;
        }

        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';  // Null-terminate the received string
            std::cout << "\nServer response: " << buffer << std::endl;
        }
        else if (bytesReceived == 0) {
            std::cout << "Connection closed by server." << std::endl;
            isRunning = false;
        }
        else {
            std::cerr << "Receive failed with error: " << WSAGetLastError() << std::endl;
            isRunning = false;
        }
    }
}

//INIT
void initMessage() {
    std::string init_message = "INIT";

    if (!sendMessage(clientSocket, init_message.c_str(),(int)init_message.length())) {
        std::cerr << "Failed to send subscribe message.\n";
        isRunning = false;
    }
}

//GETPUBLISHERS
void getPublishers() {
    std::string get_publishers_message = "GETPUBLISHERS";

    if (sendMessage(clientSocket, get_publishers_message.c_str(), (int)get_publishers_message.length())) {
        std::cout << "Requesting publisher list...\n";
    }
    else {
        isRunning = false;
        std::cerr << "Failed to send get_publishers message.\n";
    }
}

//SUBSCRIBE
void subscribeMessage() {
    unsigned short publisherId;

    std::cout << "Enter Publisher ID to subscribe: ";
    std::cin >> publisherId;

    std::string subscribe_message = "SUBSCRIBE " + std::to_string(publisherId);
    if (sendMessage(clientSocket, subscribe_message.c_str(), (int)subscribe_message.length())) {
        std::cout << "Subscription request sent for Publisher ID " << publisherId << ".\n";
    }
    else {
        isRunning = false;
        std::cerr << "Failed to send subscribe message.\n";
    }
}

//UNSUBSCRIBE
void unsubscribeMessage() {
    unsigned short publisherId;

    std::cout << "Enter Publisher ID to unsubscribe: ";
    std::cin >> publisherId;

    std::string unsubscribe_message = "UNSUBSCRIBE " + std::to_string(publisherId);
    if (sendMessage(clientSocket, unsubscribe_message.c_str(), (int)unsubscribe_message.length())) {
        std::cout << "Unsubscription request sent for Publisher ID " << publisherId << ".\n";
    }
    else {
        isRunning = false;
        std::cerr << "Failed to send unsubscribe message.\n";
    }
}

// Function to handle the subscriber menu and actions
void showMenu() {
    while (isRunning) {
        //after each send message, to be sure that the buffer got reseted
        memset(messageToSend, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

        std::cout << "\nSubscriber Menu:\n";
        std::cout << "1. Subscribe to publisher\n";
        std::cout << "2. Unsubscribe from publisher\n";
        std::cout << "3. Get list of publishers\n";
        std::cout << "4. Exit\n";
        std::cout << "Enter your choice: ";

        int choice;
        std::cin >> choice;

        switch (choice) {
        case 1: {
            subscribeMessage();
            break;
        }
        case 2: {
            unsubscribeMessage();
            break;
        }
        case 3: {
            getPublishers();
            break;
        }
        case 4:
            isRunning = false;
            break;
        default:
            std::cout << "Invalid choice. Please try again.\n";
        }
        std::cin.clear();
        while (std::cin.get() != '\n');
    }
}

bool setup() {

    char buffer[DEFAULT_MESSAGE_SIZE];

    if (messageToSend == NULL) {
        std::cerr << "Can't allocated buffer." << std::endl;
        return true;
    }

    memset(messageToSend, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

    if (!InitializeWindowsSockets()) {
        std::cerr << "Winsock initialization failed." << std::endl;
        return true;
    }

    // Use the setupClientSocket from the Socket class
    clientSocket = setupClientSocket(DEFAULT_SERVER_ADDRESS, DEFAULT_SUBSCRIBER_PORT);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Failed to connect to server." << std::endl;
        WSACleanup();
        return true;
    }

    initMessage();

    std::cout << "Enter Subscriber's Id: " << std::endl;
    std::cin >> subscriberId;

    std::cin.clear();
    while (std::cin.get() != '\n');

    // Convert the number to a string
    std::string subscriberIdString = std::to_string(subscriberId);

    // Send the string data
    sendMessage(clientSocket, subscriberIdString.c_str(), (int)subscriberIdString.size());
    
    int recivedBytes = recv(clientSocket, buffer, DEFAULT_MESSAGE_SIZE, 0);

    if (recivedBytes > 0) {
        buffer[recivedBytes - 1] = '\0';  
        std::cout << buffer << std::endl;
        return false;
    }
    else if (recivedBytes == 0) {
        std::cout << "Connection closed by server." << std::endl;
        return true;
    }
    else {
        std::cerr << "Error at the initialization " << std::endl;
        return true;
    }
}