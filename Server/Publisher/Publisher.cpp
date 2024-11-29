#include <Socket.h>

#include <iostream>
#include <string.h>


int main() {

	//variables 
	int iResult=0;
	sockaddr_in serverAddress;
	unsigned short serverResponse=0;
	SOCKET publisherSocket=INVALID_SOCKET;
	unsigned short publisherIdentificator = 0;
	memset(&serverAddress, 0, sizeof(serverAddress));

	char* messageToSend = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (messageToSend == NULL) {
		std::cout << "Memory allocation failed" << std::endl;
		return 1; 
	}

	if (InitializeWindowsSockets() == false)
	{
		std::cout << "WSAStartup failed with error:" << WSAGetLastError() << std::endl;
		return 1;
	}

	//creating and setting up the socket
	publisherSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (publisherSocket == INVALID_SOCKET)
	{
		printf("Publisher socket creation failed with error: %ld\n", WSAGetLastError());
		WSACleanup();
		return 1;
	}

	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(DEFAULT_PUBLISHER_PORT);
	inet_pton(AF_INET, DEFAULT_SERVER_ADDRESS, &serverAddress.sin_addr);

	//getting the identificator for the publisher
	std::cout << "Enter the Identificator number for the publisher" << std::endl;
	std::cin >> publisherIdentificator;

	if (std::cin.fail()) {
		std::cout << "Invalid publisher identificator." << std::endl;
		return 1;
	}

	std::cin.ignore();	//like c fflush


	//connecting to the server				
	if (connect(publisherSocket, (SOCKADDR*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
	{
		printf("Unable to connect to server.\n");
		closesocket(publisherSocket);
		WSACleanup();

		return 1;
	}

	unsigned short publisherIDNetworkOrder = htons(publisherIdentificator);

	//sending the "Init" message, (the publisherID)
	iResult = send(publisherSocket, (char*)&publisherIDNetworkOrder, sizeof(unsigned short), 0);

	if (iResultIsInvalidCheck(iResult,publisherSocket,true)) {
		std::cout << "Error at sending data to the server" << WSAGetLastError() << std::endl;
		return 1;
	}

	//reciving the response from the server
	iResult = recv(publisherSocket, (char*)(&serverResponse), sizeof(serverResponse), 0);

	if (iResultIsInvalidCheck(iResult, publisherSocket, true)) {
		std::cout << "Error at reciving data from the server" << WSAGetLastError() << std::endl;
		return 1;
	}

	serverResponse = ntohs(serverResponse);

	if (serverResponse == ERR_ID_EXISTS) {
		std::cout << "Identificator already in use" << std::endl;

		closesocket(publisherSocket);
		WSACleanup();

		return 1;
	}
	else if (serverResponse == ERR_SERVER_FULL) {
		std::cout << "No more slot for publishers in the server" << std::endl;

		closesocket(publisherSocket);
		WSACleanup();

		return 1;
	}

	std::cout << "We are now a publisher, we can send our messages" << std::endl;
	char choice;

	while (true)
	{

		memset(messageToSend, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);
		std::cout << "Enter the message you want to send:" << std::endl;

		if (fgets(messageToSend, DEFAULT_MESSAGE_SIZE, stdin) == NULL) {
			std::cout << "Error reading input" << std::endl;
		}

		iResult = send(publisherSocket, (char*)messageToSend, DEFAULT_MESSAGE_SIZE, 0);

		if (iResultIsInvalidCheck(iResult, publisherSocket, true)) {
			std::cout << "Error at sending data to the server" << WSAGetLastError() << std::endl;
			return 1;
		}

		std::cout << "Do you want to continue sending messages, or do you want to quit? (type Y for closing the app)" << std::endl;
		std::cin >> choice;

		if (choice == 'y' || choice == 'Y') {
			break;
		}
		std::cin.ignore();	//like c fflush
	}

	closesocket(publisherSocket);
	WSACleanup();
	free(messageToSend);
	return 0;
}


