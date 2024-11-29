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

bool iResultIsInvalidCheck(int iResult, SOCKET socket, bool cleanUp) {

	if (iResult == 0) {
		closesocket(socket);

		if (cleanUp) {
			WSACleanup();
		}

		return true;
	}
	else if (iResult == SOCKET_ERROR) {
		closesocket(socket);

		if (cleanUp) {
			WSACleanup();
		}

		return true;
	}

	return false;
}