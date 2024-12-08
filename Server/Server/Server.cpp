#include "SubscriberData.h"
#include "PublisherData.h"
#include "ServerData.h"
#include "PublisherHandlers.h"
#include "SubscriberHandlers.h"

void displayMenu() {
    std::cout << "\nServer Menu:\n";
    std::cout << "1. Display Server Data\n";
    std::cout << "2. Exit\n";
    std::cout << "Enter your choice: ";
}

int main() {

    //ja stavio sam komentare otprilike na svakom funkciju
    //najlakse ako ovde pocinjes redom da ulazis u funkcijama koji pozivam

    //mozda negde nesto neradi, msm funkcije koji pozivam oni radi, ali ne garantujem za svakog funkcija
    //i mozda lakse ako pratis diagram, jer dosta pomogne to da bi mogao da ispratis sve ovde




    ServerDataStruct* serverDataStruct=(ServerDataStruct*)malloc(sizeof(ServerDataStruct));

    if (serverDataStruct == NULL) {
        std::cout << "Error at allocating variables" << std::endl;
        return 1;
    }

    if (!InitializeWindowsSockets()) {
        std::cout << "Cant initialize the sockets library" << std::endl;
        return 1;
    }

    //Initializating the DataStruct for the server
    //The publisherRequestHandler does contains the part where we listens connection request for someone to became a publisher

    //TODO moramo da dodamo ovde i function koji handluje sa zahtevima da neko zeli da postane subscriber (subscriberRequestHandler)
    initializeServerDataStruct(serverDataStruct, publisherRequestHandler, subscriberRequestHandler);
    
    bool isRunning = true;

    while (isRunning) {
        displayMenu();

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
    }

    cleanuUpServerDataStruct(serverDataStruct);
    free(serverDataStruct);
    return 0;
}
                                                            