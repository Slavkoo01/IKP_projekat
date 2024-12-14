#include "Socket.h"
#include "SubPubManagerHelpers.h"

// Main function
int main() {

	int iResult = 0;
	char* messageToSend = NULL;
	char* messageToRecive = NULL;
	SOCKET publisherSocket = INVALID_SOCKET;

	if (!Setup(&publisherSocket, &messageToSend,&messageToRecive)) {
		return 1;
	}

	sendMessages(&publisherSocket, messageToSend,messageToRecive);

	free(messageToSend);
	free(messageToRecive);
	socketCleanUp(publisherSocket, true);

	return 0;
}