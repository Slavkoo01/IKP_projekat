#pragma once

#include <Socket.h>
#include <iostream>
#include <string.h>

bool Setup(SOCKET* socket,char** messageToSend);
void sendMessages(SOCKET* socket, char* messageToSend);