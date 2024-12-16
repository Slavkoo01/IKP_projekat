#pragma once

#define WIN32_LEAN_AND_MEAN

#pragma comment (lib, "Ws2_32.lib")		

#include <ws2tcpip.h>
#include <winsock2.h>
#include <Windows.h>
#include <iostream>
#include <string>

#define DEFAULT_SERVER_ADDRESS "127.0.0.1"
#define DEFAULT_SUBSCRIBER_PORT 8900
#define DEFAULT_PUBLISHER_PORT  8901
#define DEFAULT_MESSAGE_SIZE 1024 

#define numberOfPublishers 100					//THREADPOOL SIZE and MAXSUB/MAXPUB set as 200 at the server, so any more of that will be just closed
#define numberOfSubscribers 100					//also important the maxSubscrier is set for 20 at the server
												//
#define messageToBeSendFromOnePublisher 5

typedef struct testStruct {
	SOCKET socket;
	HANDLE handle;
	int number;
	unsigned short id;
}testStruct;

extern testStruct publisherStructs[numberOfPublishers];
extern testStruct subscriberStructs[numberOfSubscribers];
extern HANDLE startSendingData;
extern HANDLE startSubsc;
extern bool endTest;
extern char messageToSend[DEFAULT_MESSAGE_SIZE];

SOCKET setupClientSocket(const char* serverAddress, unsigned short port);
bool sendMessage(SOCKET socket, const char* message, int messageSize);
bool receiveMessage(SOCKET socket, char* response, int bufferSize);
void createSubscribers();
void createPublishers();
DWORD WINAPI subscriber(LPVOID lpParam);
DWORD WINAPI publisher(LPVOID lpParam);
void printResults();
void cleanUp();