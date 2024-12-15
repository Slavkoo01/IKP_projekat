#include "SubPubManagerHandlers.h"

DWORD WINAPI subPubManagerHandler(LPVOID lpParam) {
	ServerDataStruct* serverData = (ServerDataStruct*)lpParam;
	char* messageToRecive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (messageToRecive == NULL) {
		std::cout << "Can't allocate a message buffer for a new incoming Publisher connection" << std::endl;
		closesocket(serverData->acceptedSubPub);
		serverData->acceptedSubPub = NULL;
		return 0;
	}

	std::cout << "SubPubManager has joined!" << std::endl;

	while (true) {
		
		memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

		int bytesReceived = recv(serverData->acceptedSubPub, messageToRecive, DEFAULT_MESSAGE_SIZE, 0);

		if (bytesReceived == 0) {
			std::cout << "The SubPubManager closed the connection" << std::endl;
			closesocket(serverData->acceptedSubPub);
			serverData->acceptedSubPub = NULL;
			break;
		}
		else if (bytesReceived < 0) {
			int error = WSAGetLastError();
			std::cout << "Some kind of error happened at the SubPubManager connection, WsaError: " << error << std::endl;
			closesocket(serverData->acceptedSubPub);
			serverData->acceptedSubPub = NULL;
			break;
		}

		//GetPublishers
		if (messageToRecive[0] == 1) {
			EnterCriticalSection(&serverData->criticalSection);
			List publisherIdList = (List)serverData->PublisherIdList;
			ListNode* current = publisherIdList.head;

			std::string publishersToSend;
			int i = 1;
			while (current) {
				unsigned short* id = (unsigned short*)current->data;
				publishersToSend += "Publisher " + std::to_string(i) + " id: " + std::to_string(*id) + "\n";
				current = current->next;
				++i;
			}

			LeaveCriticalSection(&serverData->criticalSection);
			sendMessage(serverData->acceptedSubPub, publishersToSend.c_str(), (int)publishersToSend.size());
		}
		//GetSubscribers
		else if (messageToRecive[0] == 2) {
			EnterCriticalSection(&serverData->criticalSection);
			List subscriberIdList = (List)serverData->SubscriberIdList;
			ListNode* current = subscriberIdList.head;

			std::string subscribersToSend;
			int i = 1;
			while (current) {
				unsigned short* id = (unsigned short*)current->data;
				subscribersToSend += "Subscriber " + std::to_string(i) + " id: " + std::to_string(*id) + "\n";
				current = current->next;
				++i;
			}

			LeaveCriticalSection(&serverData->criticalSection);
			sendMessage(serverData->acceptedSubPub, subscribersToSend.c_str(), (int)subscribersToSend.size());
		}
		//MakeSubscription
		else if (messageToRecive[0] == 3) {
			if (bytesReceived < 5) {
				std::string error_message = "Not enough data for making a subscription";
				sendMessage(serverData->acceptedSubPub, error_message.c_str(), (int)error_message.size());
			}else {
				unsigned short pubId = *((unsigned short*)(messageToRecive + 1));
				unsigned short subId = *((unsigned short*)(messageToRecive + 3));
				pubId = ntohs(pubId);
				subId = ntohs(subId);
				
				if (makeSubscription(serverData, subId, pubId)) {
					std::string mess = "Subscription successfully made";
					sendMessage(serverData->acceptedSubPub, mess.c_str(), (int)mess.size());
					std::cout << "SubPubManager has made a subscription!" << std::endl;
				}
				else {
					std::string mess = "Subscription failed, Sub or Pub got removed or the subscription already exists";
					sendMessage(serverData->acceptedSubPub, mess.c_str(), (int)mess.size());
				}
			}
		}
		//MakeUnsubscription
		else if (messageToRecive[0] == 4) {
			if (bytesReceived < 5) {
				std::string error_message = "Not enough data for making a unsubscription";
				sendMessage(serverData->acceptedSubPub, error_message.c_str(), (int)error_message.size());
			}
			else {
				unsigned short pubId = *((unsigned short*)(messageToRecive + 1));
				unsigned short subId = *((unsigned short*)(messageToRecive + 3));
				pubId = ntohs(pubId);
				subId = ntohs(subId);

				if (makeUnsubscription(serverData, subId, pubId)) {
					std::string mess = "UnSubscription successfully made";
					sendMessage(serverData->acceptedSubPub, mess.c_str(), (int)mess.size());
					std::cout << "SubPubManager has made a unsubscription!" << std::endl;
				}
				else {
					std::string mess = "UnSubscription failed, Sub or Pub got removed or the subscription doesn't exists";
					sendMessage(serverData->acceptedSubPub, mess.c_str(), (int)mess.size());
				}
			}
		}
		//Change MaxSubscribers
		else if(messageToRecive[0]==5){
			if (bytesReceived < 5) {
				std::string error_message = "Not enough data for changing the maxSubscribers";
				sendMessage(serverData->acceptedSubPub, error_message.c_str(), (int)error_message.size());
			}
			else {
				unsigned short pubId = *((unsigned short*)(messageToRecive + 1));
				unsigned short maxSubscribers= *((unsigned short*)(messageToRecive + 3));
				pubId = ntohs(pubId);
				maxSubscribers = ntohs(maxSubscribers);

				if (changeMaxSubscribersOnPublisher(serverData,pubId,maxSubscribers)) {
					std::string mess = "MaxSubscribers successfully  changed";
					sendMessage(serverData->acceptedSubPub, mess.c_str(), (int)mess.size());
					std::cout << "SubPubManager changed a maxSubscriber number!" << std::endl;
				}
				else {
					std::string mess = "MaxSubscribers change failed";
					sendMessage(serverData->acceptedSubPub, mess.c_str(), (int)mess.size());
				}
			}
		}
		else {
			std::string error_message = "Not supported command for the SupPubManager";
			sendMessage(serverData->acceptedSubPub, error_message.c_str(), (int)error_message.size());
		}
	}
	free(messageToRecive);
	std::cout << "SubPubManager has disconnected!" << std::endl;
}

DWORD WINAPI subPubManagerListener(LPVOID lpParam) {

	sockaddr_in clientAddr;
	int clientAddrSize = sizeof(clientAddr);
	HANDLE acceptedSubPubManagerThread = NULL;
	ServerDataStruct* serverData = (ServerDataStruct*)lpParam;

	serverData->subPubListener = setupListenerSocket(DEFAULT_SUBPUBMANAGER_PORT);
	serverData->acceptedSubPub = NULL;
	if (serverData->subPubListener == INVALID_SOCKET) {
		std::cout << "Invalid socket for the SubPubManager Listener" << std::endl;
		closesocket(serverData->subPubListener);
		return 0;
	}

	while (true) {

		SOCKET clientSocket = accept(serverData->subPubListener, (SOCKADDR*)&clientAddr, &clientAddrSize);

		if (clientSocket == INVALID_SOCKET) {
			int error = WSAGetLastError();
			if (error == WSAEINTR) {
				std::cout << "Socket for the SubPubManager  got closed" << std::endl;
				closesocket(clientSocket);
				break;
			}
			else {
				std::cout << "Error happened when accepting a SubPubManager" << error << " , but we keep on going" << std::endl;
				continue;
			}
		}

		if (serverData->acceptedSubPub!=NULL) {

			unsigned short err_server_full = ERR_SERVER_FULL;
			err_server_full = htons(err_server_full);

			std::cout << "No more space for SubPubManager in the server" << std::endl;
			sendMessage(clientSocket, (const char*)&err_server_full, sizeof(unsigned short));
			closesocket(clientSocket);
			continue;
		}

		serverData->acceptedSubPub = clientSocket;

		acceptedSubPubManagerThread= CreateThread(NULL, 0, subPubManagerHandler, (void*)serverData, 0, NULL);
	}

	return 0;
}