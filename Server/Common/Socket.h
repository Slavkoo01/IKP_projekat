#ifndef SOCKET_H
#define SOCKET_H

#define WIN32_LEAN_AND_MEAN

#pragma comment (lib, "Ws2_32.lib")			//#pragma comment (lib, "Mswsock.lib")

#include <ws2tcpip.h>
#include <winsock2.h>

#define DEFAULT_SERVER_ADDRESS "127.0.0.1"
#define DEFAULT_SUBSCRIBER_PORT 8900
#define DEFAULT_PUBLISHER_PORT  8901

#define ERR_ID_EXISTS 0xF000
#define ERR_SERVER_FULL 0x0F00
#define REQ_ACCEPTED 0x00FF

#define DEFAULT_MESSAGE_SIZE 4096 

bool InitializeWindowsSockets();
bool iResultIsInvalidCheck(int iResult, SOCKET socket, bool cleanUp);


#endif