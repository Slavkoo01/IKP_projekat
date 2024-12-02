#include "ServerData.h"
#include "PublisherHandlers.h"
#include <iostream>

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

    initializeServerDataStruct(serverDataStruct);

    cleanuUpServerDataStruct(serverDataStruct);
    free(serverDataStruct);
    return 0;
}
                                                            