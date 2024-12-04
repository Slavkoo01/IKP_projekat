#include <Socket.h>
#include <iostream>
#include <string.h>

int main() {

	//Initialize the library, and the variables
	int iResult = 0;
	char* messageToSend;
	unsigned short serverResponse = 0;
	unsigned short publisherIdentificator = 0;
	SOCKET publisherSocket = INVALID_SOCKET;

	if (InitializeWindowsSockets() == false)
	{
		std::cout << "WSAStartup failed with error:" << WSAGetLastError() << std::endl;
		return 1;
	}

	//Getting the identificator for the publisher
	std::cout << "Enter the Identificator number for the publisher" << std::endl;
	std::cin >> publisherIdentificator;
	std::cin.ignore();	//like  in c the fflush

	if (std::cin.fail()) {
		std::cout << "Invalid publisher identificator." << std::endl;
		WSACleanup();
		return 1;
	}

	//Creating the socket and and connecting to the server
	publisherSocket = setupClientSocket(DEFAULT_SERVER_ADDRESS, DEFAULT_PUBLISHER_PORT);

	if (publisherSocket == INVALID_SOCKET)
	{
		printf("Publisher socket creation and connect to the server failed with error: %ld\n", WSAGetLastError());
		WSACleanup();
		return 1;
	}

	//Sending the "Init" message, (the publisherID)
	publisherIdentificator = htons(publisherIdentificator);

	if (!sendMessage(publisherSocket, (const char*)&publisherIdentificator, sizeof(unsigned short))) {
		std::cout << "Error at sending data to the server" << WSAGetLastError() << std::endl;
		socketCleanUp(publisherSocket, true);
		return 1;
	}

	//Reciving the response from the server
	if (!receiveMessage(publisherSocket, (char*)(&serverResponse), sizeof(serverResponse))) {
		std::cout << "Error at reciving data from the server" << WSAGetLastError() << std::endl;
		socketCleanUp(publisherSocket, true);
		return 1;
	}

	serverResponse = ntohs(serverResponse);

	//checking if we became a publisher or got some kind of error
	if (serverResponse == ERR_ID_EXISTS) {
		std::cout << "Identificator already in use" << std::endl;
		socketCleanUp(publisherSocket, true);
		return 1;
	}
	else if (serverResponse == ERR_SERVER_FULL) {
		std::cout << "No more slot for publishers in the server" << std::endl;
		socketCleanUp(publisherSocket, true);
		return 1;
	}

	//We start to send out our messages
	std::cout << "We are now a publisher, we can send our messages" << std::endl;

	messageToSend = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (messageToSend == NULL) {
		std::cout << "Memory allocation failed" << std::endl;
		socketCleanUp(publisherSocket, true);
		return 1;
	}

	while (true)
	{
		//deleting all the values inside our buffer
		memset(messageToSend, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);
		std::cout << "Enter the message you want to send (press Enter to quit):" << std::endl;

		//inputing our message
		if (fgets(messageToSend, DEFAULT_MESSAGE_SIZE, stdin) == NULL) {
			std::cout << "Error reading input" << std::endl;
			continue;
		}

		size_t messageLength = strlen(messageToSend);
		if (messageLength > 0 && messageToSend[messageLength - 1] == '\n') {
			messageToSend[messageLength - 1] = '\0';
			messageLength--;
		}

		if (messageLength == (DEFAULT_MESSAGE_SIZE - 1) && messageToSend[messageLength - 1] != '\0') {
			int ch;
			while ((ch = getchar()) != '\n' && ch != EOF);
		}

		//stopping the publisher
		if (messageLength == 0) {
			std::cout << "Exiting the app" << std::endl;
			break;
		}

		//Sending message to the server
		if (!sendMessage(publisherSocket, messageToSend,(int)messageLength)) {
			std::cout << "Error sending the message" << std::endl;
			break;
		}
	}

	//Cleanup
	free(messageToSend);
	socketCleanUp(publisherSocket, true);

	return 0;
}