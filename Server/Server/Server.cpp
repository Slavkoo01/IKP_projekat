#include "SubscriberData.h"
#include "PublisherData.h"
#include "ServerData.h"
#include "PublisherHandlers.h"

int main() {
    ServerDataStruct* serverDataStruct=(ServerDataStruct*)malloc(sizeof(ServerDataStruct));

    if (serverDataStruct == NULL) {
        std::cout << "Error at allocating variables" << std::endl;
        return 1;
    }

    if (!InitializeWindowsSockets()) {
        std::cout << "Cant initialize the sockets library" << std::endl;
        return 1;
    }

    initializeServerDataStruct(serverDataStruct,publisherRequestHandler);

    std::cout << "Type something to close the app" << std::endl;
    char c;
    std::cin >> c;



    //TODO more checking on DataServer, i fixed some buggs, but there is chance for more

    cleanuUpServerDataStruct(serverDataStruct);
    free(serverDataStruct);
    return 0;
}
                                                            