#pragma once

//include all the libraries
#include <iostream>
#include <thread>
#include <atomic>
#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>
#include "Socket.h"  

// Declaration of global variables to manage asynchronous operations
extern std::atomic<bool> isRunning; 
extern SOCKET clientSocket;        
extern unsigned short subscriberId; 
extern char* messageToSend;

//definitions of the methods
void receiveMessages();
void initMessage();
void getPublishers();
void subscribeMessage();
void unsubscribeMessage();
void showMenu();
bool setup();