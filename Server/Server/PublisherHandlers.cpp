#include "PublisherHandlers.h"

DWORD WINAPI publisherRequestHandler(LPVOID lpParam){

	TaskData* taskData;
	sockaddr_in clientAddr;
	int clientAddrSize = sizeof(clientAddr);
	ServerDataStruct* serverData = (ServerDataStruct*)lpParam;
	serverData->publiserListener = setupListenerSocket(DEFAULT_PUBLISHER_PORT);
	
	if (serverData->publiserListener == INVALID_SOCKET) {
		//error handling
	}

	while (true) {

		SOCKET clientSocket = accept(serverData->publiserListener, (SOCKADDR*)&clientAddr, &clientAddrSize);

		if(clientSocket == INVALID_SOCKET) {
			int error = WSAGetLastError();
			if (error == WSAEINTR) {
				//the main thread closed our listener,so we have to start the shutdown also for this thread
				//free....
				break;
			}
		}

		taskData = (TaskData*)malloc(sizeof(TaskData));
		taskData->serverData = serverData;
		taskData->socket = clientSocket;

		enqueue_task(&serverData->PubHandlerThreadPool, publisherHandler, taskData);
	}
}

//should be "private" bcs is not used from outside
void publisherHandler(void* arg) {
	TaskData taskData = *((TaskData*)arg);

	//reciving the init message, checking if the ID is used, if not creating the struct for the publisher, then add to the dictionar
	//and starting the reciving the messages
}
