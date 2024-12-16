#include "ServerData.h"

#define MAX_PUBLISHER_NUM 200

struct TaskData {
    ServerDataStruct* serverData;
    SOCKET socket;
};

void publisherHandler(void* arg);
DWORD WINAPI publisherRequestHandler(LPVOID lpParam);