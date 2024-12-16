#include "SubPubManagerHelpers.h"


bool Setup(SOCKET* socket, char** messageToSend, char** mesageToRecive) {

	*messageToSend = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (*messageToSend == NULL) {
		std::cout << "Memory allocation failed" << std::endl;
		return false;
	}

	*mesageToRecive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (*mesageToRecive == NULL) {
		std::cout << "Memory allocation failed" << std::endl;
		return false;
	}

	//Init winsockets
	if (InitializeWindowsSockets() == false)
	{
		std::cout << "WSAStartup failed with error:" << WSAGetLastError() << std::endl;
		return false;
	}

	*socket = setupClientSocket(DEFAULT_SERVER_ADDRESS, DEFAULT_SUBPUBMANAGER_PORT);

	if (*socket == INVALID_SOCKET)
	{
		printf("SubPubManager socket creation and connect to the server failed with error: %ld\n", WSAGetLastError());
		WSACleanup();
		return false;
	}
	return true;
}

bool receiveMessages(SOCKET* socket,char* messageToRecive) {

		int bytesReceived = recv(*socket, messageToRecive, DEFAULT_MESSAGE_SIZE, 0);

		if (bytesReceived == DEFAULT_MESSAGE_SIZE) {
			bytesReceived--;
		}

		if (bytesReceived > 0) {
			messageToRecive[bytesReceived] = '\0';  // Null-terminate the received string
			std::cout << "\nServer response: " << messageToRecive << std::endl;
			return true;
		}
		else if (bytesReceived == 0) {
			std::cout << "Connection closed by server." << std::endl;
			return false;
		}
		else {
			std::cerr << "Receive failed with error: " << WSAGetLastError() << std::endl;
			return false;
		}
}

void getAllPublishers(SOCKET* socket, char* messageToSend) {
	messageToSend[0] = 1;
	sendMessage(*socket, messageToSend, 1);
}

void getAllSubscribers(SOCKET* socket, char* messageToSend) {
	messageToSend[0] = 2;
	sendMessage(*socket, messageToSend, 1);
}

bool makeSubscription(SOCKET* socket, char* messageToSend) {
	unsigned short id;
	messageToSend[0] = 3;
	std::cout << "Enter the Publisher ID:" << std::endl;
	std::cin >> id;
	*((unsigned short*)&messageToSend[1]) = htons(id);

	std::cout << "Enter the Subscriber ID:" << std::endl;
	std::cin >> id;
	*((unsigned short*)&messageToSend[3]) = htons(id);

	if (std::cin.fail()) {
		return false;
	}

	sendMessage(*socket, messageToSend, 5);
	return true;
}

bool makeUnSubscription(SOCKET* socket, char* messageToSend) {
	unsigned short id;
	messageToSend[0] = 4;
	std::cout << "Enter the Publisher ID:" << std::endl;
	std::cin >> id;
	*((unsigned short*)&messageToSend[1]) = htons(id);

	std::cout << "Enter the Subscriber ID:" << std::endl;
	std::cin >> id;
	*((unsigned short*)&messageToSend[3]) = htons(id);

	if (std::cin.fail()) {
		return false;
	}

	sendMessage(*socket, messageToSend, 5);
	return true;
}

bool changeMaxSubscribers(SOCKET* socket, char* messageToSend) {
	unsigned short id;
	messageToSend[0] = 5;
	std::cout << "Enter the Publisher ID:" << std::endl;
	std::cin >> id;
	*((unsigned short*)&messageToSend[1]) = htons(id);

	std::cout << "Enter the new maxSubscribers:" << std::endl;
	std::cin >> id;
	*((unsigned short*)&messageToSend[3]) = htons(id);

	if (std::cin.fail()) {
		return false;
	}

	sendMessage(*socket, messageToSend, 5);
	return true;
}

void sendMessages(SOCKET* socket, char* messageToSend, char* messageToRecive) {
	bool skip = false;
	bool end = false;
	while (true)
	{
		skip = false;
		//deleting all the values inside our buffer
		memset(messageToSend, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);
		memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);
		std::cout << "Choice your option:" << std::endl;
		std::cout << "1)Get all the publishers" << std::endl;
		std::cout << "2)Get all the subscribers" << std::endl;
		std::cout << "3)Make a subscription" << std::endl;
		std::cout << "4)Make an unsubscription" << std::endl;
		std::cout << "5)Change the maxSubscribers" << std::endl;
		std::cout << "6)Exit" << std::endl;
		int choice;
		std::cin >> choice;

		switch (choice) {
		case 1: {
			getAllPublishers(socket,messageToSend);
			break;				
		}
		case 2: {
			getAllSubscribers(socket, messageToSend);
			break;
		}
		case 3: {
			skip = !makeSubscription(socket, messageToSend);
			break;
		}
		case 4: {
			skip = !makeUnSubscription(socket, messageToSend);
			break;
		}		
		case 5: {
			skip = !changeMaxSubscribers(socket, messageToSend);
			break;
		}
		case 6: {
			end = true;
			break;
		}
		default:
			std::cout << "Invalid choice. Please try again.\n";
			continue;
		}
		std::cin.clear();
		while (std::cin.get() != '\n');

		if (end) break;

		if (skip) continue;

		if (!receiveMessages(socket, messageToRecive)) {
			break;
		}
	}
}