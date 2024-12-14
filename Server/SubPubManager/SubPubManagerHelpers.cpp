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
}

void sendMessages(SOCKET* socket, char* messageToSend, char* messageToRecive) {

	while (true)
	{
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
			break;				//functions to  be made
		}
		case 2: {
			break;
		}
		case 3: {
			break;
		}
		case 4: {
			break;
		}		
		case 5: {
			break;
		}
		case 6: {
			break;
		}
		default:
			std::cout << "Invalid choice. Please try again.\n";
		}
		std::cin.clear();
		while (std::cin.get() != '\n');
	}


}