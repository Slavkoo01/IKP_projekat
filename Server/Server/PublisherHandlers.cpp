#include "PublisherHandlers.h"

void publisherHandler(void* arg) {

	char* messageToRecive;
	int timeoutMs = SOCKET_TIMEOUT;
	unsigned short pubIdentificator;
	TaskData taskData = *((TaskData*)arg);
	PubDataStruct* pubData;

	messageToRecive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (messageToRecive == NULL) {
		std::cout << "Can't allocate a message buffer for a new incoming Publisher connection" << std::endl;
		closesocket(taskData.socket);
		free(arg);							//and bcs that method is running in the threadPool then the threadpool will do our job to decrement the running pub Handlers
		return;
	}

	memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs)) == SOCKET_ERROR) {
		std::cout << "Can't set up the new incoming Publihser conneciton socket to have a timeout" << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}

	int bytesReceived = recv(taskData.socket, messageToRecive, DEFAULT_MESSAGE_SIZE - 1, 0);

	if (bytesReceived < 2 && bytesReceived>0) {															//expecting unsigned short value for identificator
		std::cout << "The Publihser send not enough data for the initialization process" << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}
	else if (bytesReceived == 0) {
		std::cout << "The Publihser closed the connection at the initialization phase" << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}
	else if (bytesReceived < 0) {
		int error = WSAGetLastError();
		if (error == WSAETIMEDOUT) {
			std::cout << "The Publihser didn't send the init message, timeout happened" << std::endl;
			closesocket(taskData.socket);
			free(arg);
			return;
		}
		else {
			std::cout << "Some kind of error happened at the Publihser initialization, WsaError: " << error << std::endl;
			closesocket(taskData.socket);
			free(arg);
			return;
		}
	}

	//everything for now is good so we get the id

	pubIdentificator = *(unsigned short*)messageToRecive;
	pubIdentificator = ntohs(pubIdentificator);

	pubData = (PubDataStruct*)malloc(sizeof(PubDataStruct));

	if (pubData == NULL) {
		std::cout << "Can't allocate memory for the Publisher Data Struct for id:" << pubIdentificator << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}

	initializePubDataStruct(pubData, pubIdentificator, MAX_PUBLISHER_NUM, taskData.socket);

	if (!addPublisher(taskData.serverData, pubData)) {
		unsigned short err_id_exists = ERR_ID_EXISTS;

		std::cout << "Conflict with the Publisher Identificator, closing the connection, pubID:" << pubIdentificator << std::endl;
		sendMessage(taskData.socket, (const char*)&err_id_exists, sizeof(unsigned short));
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}

	unsigned long noTimeout = 0;

	if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&noTimeout, sizeof(noTimeout)) == SOCKET_ERROR) {
		std::cout << "Failed to remove the timeout from the Publisher socket, pubID:" << pubIdentificator << std::endl;
		removePublisher(taskData.serverData, pubIdentificator);
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}

	unsigned short req_accepted = REQ_ACCEPTED;

	if (!sendMessage(taskData.socket, (const char*)&req_accepted, sizeof(unsigned short)))
	{
		std::cout << "Failed to send success message to the Publisher , pubID:" << pubIdentificator << std::endl;
		removePublisher(taskData.serverData, pubIdentificator);
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}
	
	//start to recv the messages
	while (true) {

		//to ensure we have empty buffer
		memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

		int bytesReceived = recv(taskData.socket, messageToRecive, DEFAULT_MESSAGE_SIZE - 1, 0);
		messageToRecive[DEFAULT_MESSAGE_SIZE - 1] = '\0';

		if (bytesReceived == SOCKET_ERROR) {
			int error = WSAGetLastError();
			std::cout << "Error occurred during recv: " << error << " at pubID:" << pubIdentificator << std::endl;
			break;
		}
		else if (bytesReceived == 0) {
			std::cout << "Publisher connection closed, pubID:" << pubIdentificator << std::endl;
			break;
		}

		//adding the message to the subscribers queue
		addMessageToSubscriberQueue(pubData, messageToRecive);
	}

	removePublisher(taskData.serverData, pubIdentificator);
	closesocket(taskData.socket);
	cleanupPubDataStruct(pubData);
	free(pubData);
	free(arg);

	return;
}


DWORD WINAPI publisherRequestHandler(LPVOID lpParam) {

	TaskData* taskData;
	sockaddr_in clientAddr;
	int clientAddrSize = sizeof(clientAddr);
	ServerDataStruct* serverData = (ServerDataStruct*)lpParam;
	serverData->publiserListener = setupListenerSocket(DEFAULT_PUBLISHER_PORT);

	if (serverData->publiserListener == INVALID_SOCKET) {
		std::cout << "Invalid socket for the Publisher Listener" << std::endl;
		closesocket(serverData->publiserListener);
		return 0;
	}

	while (true) {

		SOCKET clientSocket = accept(serverData->publiserListener, (SOCKADDR*)&clientAddr, &clientAddrSize);

		if (clientSocket == INVALID_SOCKET) {
			int error = WSAGetLastError();
			if (error == WSAEINTR) {
				std::cout << "Socket for the Publisher Listener got closed" << std::endl;
				closesocket(clientSocket);														//and the pub listener will closed from the main
				closesocket(serverData->publiserListener);
				break;
			}
			else {
				std::cout << "Error happened when accepting a Publisher" << error << " , but we keep on going" << std::endl;
				continue;
			}
		}

		if (get_running_threads(&(serverData->PubHandlerThreadPool)) == MAX_PUBLISHER_NUM) {
			unsigned short err_server_fulL = ERR_SERVER_FULL;
			std::cout << "No more space for publishers in the server" << std::endl;
			sendMessage(clientSocket, (const char*)&err_server_fulL, sizeof(unsigned short));
			closesocket(clientSocket);
			continue;
		}

		taskData = (TaskData*)malloc(sizeof(TaskData));												//the publisherHandler job to free that

		if (taskData == NULL) {
			std::cout << "Can't allocate for taskData for the publisher" << std::endl;
			closesocket(clientSocket);
			continue;
		}

		taskData->serverData = serverData;
		taskData->socket = clientSocket;

		enqueue_task(&serverData->PubHandlerThreadPool, publisherHandler, taskData);

	}

	return 0;
}
