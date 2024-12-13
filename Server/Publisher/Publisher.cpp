#include "PublisherHelpers.h"

int main() {

	int iResult = 0;
	char* messageToSend=NULL;
	SOCKET publisherSocket = INVALID_SOCKET;

	if (!Setup(&publisherSocket, &messageToSend)) {
		return 1;
	}

	sendMessages(&publisherSocket, messageToSend);

	free(messageToSend);
	socketCleanUp(publisherSocket, true);

	return 0;
}