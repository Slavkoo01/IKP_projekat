#include "PublisherHelpers.h"

bool Setup(SOCKET* socket, char** messageToSend) {

	unsigned short id = 0;
	*messageToSend = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (*messageToSend == NULL) {
		std::cout << "Memory allocation failed" << std::endl;
		return false;
	}

	//Init winsockets
	if (InitializeWindowsSockets() == false)
	{
		std::cout << "WSAStartup failed with error:" << WSAGetLastError() << std::endl;
		return false;
	}

	//Getting the identificator for the publisher
	std::cout << "Enter the Identificator number for the publisher" << std::endl;
	std::cin >> id;
	std::cin.ignore();	

	if (std::cin.fail()) {
		std::cout << "Invalid publisher identificator." << std::endl;
		WSACleanup();
		return false;
	}

	//Creating the socket and and connecting to the server
	*socket = setupClientSocket(DEFAULT_SERVER_ADDRESS, DEFAULT_PUBLISHER_PORT);

	if (*socket == INVALID_SOCKET)
	{
		printf("Publisher socket creation and connect to the server failed with error: %ld\n", WSAGetLastError());
		WSACleanup();
		return false;
	}

	//Sending the "Init" message, (the publisherID)
	id = htons(id);

	if (!sendMessage(*socket, (const char*)&id, sizeof(unsigned short))) {
		std::cout << "Error at sending data to the server" << WSAGetLastError() << std::endl;
		socketCleanUp(*socket, true);
		return false;
	}

	unsigned short serverResponse=0;

	//Reciving the response from the server
	if (!receiveMessage(*socket, (char*)(&serverResponse), sizeof(serverResponse))) {
		std::cout << "Error at reciving data from the server" << WSAGetLastError() << std::endl;
		socketCleanUp(*socket, true);
		return false;
	}

	serverResponse = ntohs(serverResponse);

	//checking if we became a publisher or got some kind of error
	if (serverResponse == ERR_ID_EXISTS) {
		std::cout << "Identificator already in use" << std::endl;
		socketCleanUp(*socket, true);
		return false;
	}
	else if (serverResponse == ERR_SERVER_FULL) {
		std::cout << "No more slot for publishers in the server" << std::endl;
		socketCleanUp(*socket, true);
		return false;
	}

	std::cout << "We are now a publisher, we can send our messages" << std::endl;
	return true;
}

void sendMessages(SOCKET* socket, char* messageToSend) {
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
		if (!sendMessage(*socket, messageToSend, (int)messageLength)) {
			std::cout << "Error sending the message" << std::endl;
			break;
		}
	}
}