#include "PublisherHandlers.h"

//PublisherHandler function
void publisherHandler(void* arg) {

	PubDataStruct* pubData;
	int timeoutMs = SOCKET_TIMEOUT;
	unsigned short pubIdentificator;
	TaskData taskData = *((TaskData*)arg);
	char* messageToRecive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (messageToRecive == NULL) {
		std::cout << "Can't allocate a message buffer for a new incoming Publisher connection" << std::endl;
		closesocket(taskData.socket);
		free(arg);						
		return;
	}

	memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

	//Set timeout for reciving the pubID
	if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs)) == SOCKET_ERROR) {
		std::cout << "Can't set up the new incoming Publihser conneciton socket to have a timeout" << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}

	//recv PubID
	int bytesReceived = recv(taskData.socket, messageToRecive, DEFAULT_MESSAGE_SIZE , 0);

	if (bytesReceived < 2 && bytesReceived>0) {															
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

	//PubDataStruct init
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
	
	//addPublisher
	if (!addPublisher(taskData.serverData, pubData)) {
		unsigned short err_id_exists = ERR_ID_EXISTS;
		err_id_exists = htons(err_id_exists);
		std::cout << "Conflict with the Publisher Identificator, closing the connection, pubID:" << pubIdentificator << std::endl;
		sendMessage(taskData.socket, (const char*)&err_id_exists, sizeof(unsigned short));
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}

	unsigned long noTimeout = 0;

	//back to no timeout
	if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&noTimeout, sizeof(noTimeout)) == SOCKET_ERROR) {
		std::cout << "Failed to remove the timeout from the Publisher socket, pubID:" << pubIdentificator << std::endl;
		removePublisher(taskData.serverData, pubData);
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}

	unsigned short req_accepted = REQ_ACCEPTED;
	req_accepted = htons(req_accepted);

	//approve the publisher request
	if (!sendMessage(taskData.socket, (const char*)&req_accepted, sizeof(unsigned short)))
	{
		std::cout << "Failed to send success message to the Publisher , pubID:" << pubIdentificator << std::endl;
		removePublisher(taskData.serverData, pubData);
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}
	
	std::cout << "Publisher with id has joined:" << pubIdentificator << std::endl;

	//reciving the messages from the pub
	while (true) {

		memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

		int bytesReceived = recv(taskData.socket, messageToRecive, DEFAULT_MESSAGE_SIZE , 0);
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

		addMessageToSubscriberQueue(pubData, messageToRecive);
	}

	//cleanup
	removePublisher(taskData.serverData, pubData);
	cleanupPubDataStruct(pubData);
	free(messageToRecive);
	free(pubData);
	free(arg);

	return;
}

//PublisherRequestHandler, accepting the incoming publisher connection requests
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
				std::cout << "Socket for the Publisher  got closed" << std::endl;
				closesocket(clientSocket);														
				break;
			}
			else {
				std::cout << "Error happened when accepting a Publisher" << error << " , but we keep on going" << std::endl;
				continue;
			}
		}

		if (get_running_threads(&(serverData->PubHandlerThreadPool)) == MAX_PUBLISHER_NUM) {
			
			unsigned short err_server_full = ERR_SERVER_FULL;
			err_server_full = htons(err_server_full);

			std::cout << "No more space for publishers in the server" << std::endl;
			sendMessage(clientSocket, (const char*)&err_server_full, sizeof(unsigned short));
			closesocket(clientSocket);
			continue;
		}

		taskData = (TaskData*)malloc(sizeof(TaskData));											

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