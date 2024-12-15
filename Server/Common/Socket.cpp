#include "pch.h"
#include "Socket.h"

bool InitializeWindowsSockets()
{
	WSADATA wsaData;

	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{
		return false;
	}

	return true;
}

SOCKET setupListenerSocket(unsigned short port) {

	SOCKET listenerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (listenerSocket == INVALID_SOCKET) {
		return INVALID_SOCKET;
	}

	sockaddr_in serverAddr;
	memset(&serverAddr, 0, sizeof(serverAddr));

	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(port);  
	serverAddr.sin_addr.s_addr = INADDR_ANY; 

	if (bind(listenerSocket, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
		closesocket(listenerSocket);
		return INVALID_SOCKET;
	}

	if (listen(listenerSocket, SOMAXCONN) == SOCKET_ERROR) {
		closesocket(listenerSocket);
		return INVALID_SOCKET;
	}

	return listenerSocket;
}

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

bool receiveMessage(SOCKET socket,char* response, int bufferSize){

	int iResult = recv(socket, response, bufferSize, 0);

	if (iResult <= 0) {
		return false;
	}

	return true;
}

void socketCleanUp(SOCKET socket, bool WSACleanUp) {

	closesocket(socket);
	
	if (WSACleanUp) {
		WSACleanup();
	}
}

bool enableNoneBlockingMode(SOCKET& socket) {
	u_long mode = 1;
	if (ioctlsocket(socket, FIONBIO, &mode) != NO_ERROR) {
		int error = WSAGetLastError();
		std::cout << "Failed to set non-blocking mode: " << error << std::endl;
		closesocket(socket);
		return false;
	}
	return true;
}