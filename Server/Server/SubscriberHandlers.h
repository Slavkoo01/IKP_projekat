#include "ServerData.h"

#define MAX_SUBSCRIBER_NUM 20


struct TaskSubData {

    ServerDataStruct* serverData;
    SOCKET socket;

};


void subscriberHandler(void* arg);
DWORD WINAPI subscriberRequestHandler(LPVOID lpParam);
