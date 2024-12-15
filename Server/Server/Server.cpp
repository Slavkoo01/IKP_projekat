#include "SubscriberData.h"
#include "PublisherData.h"
#include "ServerData.h"
#include "PublisherHandlers.h"
#include "SubscriberHandlers.h"
#include "SubPubManagerHandlers.h"

int main() {

    if (!InitializeWindowsSockets()) {
        std::cout << "Cant initialize the sockets library" << std::endl;
        return 1;
    }


    ServerDataStruct* serverDataStruct=(ServerDataStruct*)malloc(sizeof(ServerDataStruct));

    if (serverDataStruct == NULL) {
        std::cout << "Error at allocating variables" << std::endl;
        return 1;
    }


    initializeServerDataStruct(serverDataStruct, publisherRequestHandler, subscriberRequestHandler,subPubManagerListener);
    
    bool isRunning = true;

    while (isRunning) {

        std::cout << "\nServer Menu:\n";
        std::cout << "1. Display Server Data\n";
        std::cout << "2. Exit\n";
        std::cout << "Enter your choice: ";

        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1:
                displayServerData(*serverDataStruct); 
                break;
            case 2:
                std::cout << "Exiting application..." << std::endl;
                isRunning = false; 
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
        std::cin.clear();
        while (std::cin.get() != '\n');
    }

    cleanuUpServerDataStruct(serverDataStruct);
    WSACleanup();
    free(serverDataStruct);
    return 0;
}                                                 