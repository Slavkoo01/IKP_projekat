#include "SubscriberData.h"
#include "PublisherData.h"
#include "ServerData.h"
#include "PublisherHandlers.h"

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
    initializeServerDataStruct(serverDataStruct,publisherRequestHandler);

    std::cout << "Type something to close the app" << std::endl;
    char c;
    std::cin >> c;


    cleanuUpServerDataStruct(serverDataStruct);
    free(serverDataStruct);
    return 0;
}
                                                            