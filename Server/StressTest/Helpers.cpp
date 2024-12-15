#include "Helpers.h"

SOCKET setupClientSocket(const char* serverAddress, unsigned short port) {

	SOCKET socket = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (socket == INVALID_SOCKET) {
		return INVALID_SOCKET;
	}

	sockaddr_in serverAddr;
	memset(&serverAddr, 0, sizeof(serverAddr));

	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(port);
	inet_pton(AF_INET, serverAddress, &serverAddr.sin_addr);

	if (connect(socket, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
		closesocket(socket);
		return INVALID_SOCKET;
	}

	return socket;
}

bool sendMessage(SOCKET socket, const char* message, int messageSize) {

	int iResult = send(socket, message, messageSize, 0);

	if (iResult == SOCKET_ERROR) {
		return false;
	}

	return true;
}

bool receiveMessage(SOCKET socket, char* response, int bufferSize) {

	int iResult = recv(socket, response, bufferSize, 0);

	if (iResult <= 0) {
		return false;
	}

	return true;
}

void createSubscribers() {
	for (unsigned short i = 0; i < numberOfSubscribers;i++) 
	{
		subscriberStructs[i].id = i;
		subscriberStructs[i].handle= CreateThread(NULL, 0, subscriber, (void*)&(subscriberStructs[i]), 0, NULL);
	}
}

void createPublishers() {
	for (unsigned short i = 0; i < numberOfPublishers; i++)
	{
		subscriberStructs[i].id = i;
		publisherStructs[i].handle = CreateThread(NULL, 0, publisher, (void*)&(publisherStructs[i]), 0, NULL);
	}
}

DWORD WINAPI subscriber(LPVOID lpParam) {

	char buffer[DEFAULT_MESSAGE_SIZE];
	testStruct* data = (testStruct*)lpParam;
	data->socket = setupClientSocket(DEFAULT_SERVER_ADDRESS, DEFAULT_SUBSCRIBER_PORT);

	if (data->socket == INVALID_SOCKET) {
		return 1;
	}

	std::string subscriberIdString = std::to_string(data->id);

	// Send the string data
	if (!sendMessage(data->socket, subscriberIdString.c_str(), (int)subscriberIdString.size())) {
		return 1;
	}

	if (!receiveMessage(data->socket, buffer, DEFAULT_MESSAGE_SIZE)) {
		return;
	}

	for (unsigned short i = 0; i < numberOfPublishers; i++) {

		std::string subscribe_message = "SUBSCRIBE " + std::to_string(i);

		if (sendMessage(data->socket, subscribe_message.c_str(), (int)subscribe_message.length())) {
			
			if (!receiveMessage(data->socket, buffer, DEFAULT_MESSAGE_SIZE)) {
				return;
			}
		}
		else {
			return;
		}
	}

	while (!endTest) {
		if (!receiveMessage(data->socket, buffer, DEFAULT_MESSAGE_SIZE)) {
			return;
		}
	}
}

DWORD WINAPI publisher(LPVOID lpParam) {

	char buffer[DEFAULT_MESSAGE_SIZE];
	testStruct* data = (testStruct*)lpParam;
	data->socket = setupClientSocket(DEFAULT_SERVER_ADDRESS, DEFAULT_PUBLISHER_PORT);

	if (data->socket == INVALID_SOCKET) {
		return 1;
	}

	unsigned id = htons(data->id);

	if (!sendMessage(data->socket, (const char*)&id, sizeof(unsigned short))) {
		return false;
	}

	unsigned short serverResponse = 0;

	if (!receiveMessage(data->socket, (char*)(&serverResponse), sizeof(serverResponse))){
		return false;
	}

	serverResponse = ntohs(serverResponse);

	if (serverResponse != 0x00FF) {
		return false;
	}

	WaitForSingleObject(startSendingData, INFINITE);

	int numOfMessageToSend = 0;

	while (numOfMessageToSend != messageToBeSendFromOnePublisher) {
		if (!sendMessage(data->socket, messageToSend, DEFAULT_MESSAGE_SIZE)) {
			return;
		}
	}

	closesocket(data->socket);
}


void cleanUp() {

	for (int i = 0; i < numberOfPublishers; i++) {
		WaitForSingleObject(publisherStructs[i].handle, INFINITE);
		CloseHandle(publisherStructs[i].handle);
	}
	
	endTest = true;

	for (int i = 0; i < numberOfSubscribers; i++) {
		closesocket(subscriberStructs[i].socket);
		WaitForSingleObject(subscriberStructs[i].handle, INFINITE);
		CloseHandle(subscriberStructs[i].handle);
	}
	CloseHandle(startSendingData);
}