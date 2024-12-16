#include "ServerData.h"
#include "List.h"
#include <stdio.h>
#include <windows.h> 
#include <atomic>
#include <string>
#include <iostream>

#define MAX_SUBSCRIBER_NUM 200

struct TaskSubData {
    ServerDataStruct* serverData;
    SOCKET socket;
};

void subscriberHandler(void* arg);
DWORD WINAPI subscriberRequestHandler(LPVOID lpParam);