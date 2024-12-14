#pragma once

#include <Socket.h>
#include <iostream>
#include <string.h>

bool Setup(SOCKET* socket, char** messageToSend, char** mesageToRecive);
void sendMessages(SOCKET* socket, char* messageToSend, char* messageToRecive);