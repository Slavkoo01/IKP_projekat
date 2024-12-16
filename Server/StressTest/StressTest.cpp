#include "Helpers.h"

testStruct publisherStructs[numberOfPublishers];
testStruct subscriberStructs[numberOfSubscribers];
bool endTest=false;
HANDLE startSendingData = CreateEvent(nullptr,TRUE,FALSE,nullptr);		//da bi smo svaki publisher da pocinje da salje poruke u istom trenutku
HANDLE startSubsc = CreateEvent(nullptr,TRUE,FALSE,nullptr);		
char messageToSend[DEFAULT_MESSAGE_SIZE];

int main() {

	WSADATA wsaData;

	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{
		return false;
	}

	memset(messageToSend, 'A', DEFAULT_MESSAGE_SIZE - 1);
	messageToSend[DEFAULT_MESSAGE_SIZE - 1] = '\0';

	createPublishers();
	createSubscribers();

	std::cout << "Creating the publishers, subscribers, connecting them to the server." << std::endl;
	std::cout << "Wait a little bit to be sure, all the connection made" << std::endl;
	getchar();

	std::cout << "Starting the subscriptions" << std::endl;
	SetEvent(startSubsc);
	getchar();


	std::cout << "Publishers starts to send the data" << std::endl;
	SetEvent(startSendingData);

	std::cout << "Started with sending the data" << std::endl;
	std::cout << "Wait to be sure every message got sent" << std::endl;

	while (true) {
		char c = getchar();

		if (c == 'q') {
			break;
		}
		printResults();

	}

	printResults();
	cleanUp();

	getchar();

	return 0;
}
