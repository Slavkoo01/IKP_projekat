#ifndef PUBLISHER_HANDLER_H
#define PUBLISHER_HANDLER_H

#include "ServerData.h"

typedef struct TaskData {   
    ServerDataStruct* serverData;
    SOCKET socket;
}TaskData;

DWORD WINAPI publisherRequestHandler(LPVOID lpParam);

#endif