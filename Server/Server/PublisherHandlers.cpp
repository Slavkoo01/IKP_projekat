#include "PublisherHandlers.h"


//Na diagram ovo je PubliserHandlerThreads
void publisherHandler(void* arg) {

	char* messageToRecive;
	int timeoutMs = SOCKET_TIMEOUT;
	unsigned short pubIdentificator;
	TaskData taskData = *((TaskData*)arg);
	PubDataStruct* pubData;

	//Buffer gde mozemo sacuvamo message koji dobijemo od server-a
	messageToRecive = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

	if (messageToRecive == NULL) {
		std::cout << "Can't allocate a message buffer for a new incoming Publisher connection" << std::endl;
		closesocket(taskData.socket);
		free(arg);							//and bcs that method is running in the threadPool then the threadpool will do our job to decrement the running pub Handlers
		return;
	}

	memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

	//da ako dobijemo konnekciju, i publisher ne salje Identificator za 10s, onda da zatvaramo konnekciju,
	//jer inace ako publisher nece nikad da posalje id, onda izgubimo ovde 1 thread, i server ne radi na max publisher Number
	if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs)) == SOCKET_ERROR) {
		std::cout << "Can't set up the new incoming Publihser conneciton socket to have a timeout" << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}

	//ovde recivujemo Identificator od servera
	int bytesReceived = recv(taskData.socket, messageToRecive, DEFAULT_MESSAGE_SIZE - 1, 0);

	//Id je unsigned short (2byte) pa ako dobijemo 1 byte onda invalid ID error
	if (bytesReceived < 2 && bytesReceived>0) {															//expecting unsigned short value for identificator
		std::cout << "The Publihser send not enough data for the initialization process" << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}
	//publisher je zatvorio konnekciju
	else if (bytesReceived == 0) {
		std::cout << "The Publihser closed the connection at the initialization phase" << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}
	else if (bytesReceived < 0) {

		//error happened, zatvaramo konnekciju
		int error = WSAGetLastError();
		if (error == WSAETIMEDOUT) {
			std::cout << "The Publihser didn't send the init message, timeout happened" << std::endl;
			closesocket(taskData.socket);
			free(arg);
			return;
		}
		else {
			std::cout << "Some kind of error happened at the Publihser initialization, WsaError: " << error << std::endl;
			closesocket(taskData.socket);
			free(arg);
			return;

			//kad returnujemo u ovom publisherHandlers, mi upravo oslobodimo 1 thread u threadPool-u
		}
	}

	//everything for now is good so we get the id

	pubIdentificator = *(unsigned short*)messageToRecive;
	pubIdentificator = ntohs(pubIdentificator);

	pubData = (PubDataStruct*)malloc(sizeof(PubDataStruct));

	if (pubData == NULL) {
		std::cout << "Can't allocate memory for the Publisher Data Struct for id:" << pubIdentificator << std::endl;
		closesocket(taskData.socket);
		free(arg);
		return;
	}

	//Inicijalizujemo PublisherData Struct
	initializePubDataStruct(pubData, pubIdentificator, MAX_PUBLISHER_NUM, taskData.socket);

	//uspesno smo napravili structuru za publisher, ali do sada nikad nismo proveravali da li je zauzet taj id za publisher
	//pa probamo da dodamo u dictionary PublisherDataStruct
	if (!addPublisher(taskData.serverData, pubData)) {

		//ako nismo uspeli da dodamo-> id zauzet, posaljemo taj error za publisher, i zatvaramo konnekciju i free
		unsigned short err_id_exists = ERR_ID_EXISTS;
		err_id_exists = htons(err_id_exists);
		std::cout << "Conflict with the Publisher Identificator, closing the connection, pubID:" << pubIdentificator << std::endl;
		sendMessage(taskData.socket, (const char*)&err_id_exists, sizeof(unsigned short));
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}

	unsigned long noTimeout = 0;

	//sad vracamo timeout, da nemamo, jer nezelimo da imamo ogranicenje za publisher da u kojom intervalima mora da posalje neki message

	if (setsockopt(taskData.socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&noTimeout, sizeof(noTimeout)) == SOCKET_ERROR) {
		std::cout << "Failed to remove the timeout from the Publisher socket, pubID:" << pubIdentificator << std::endl;
		removePublisher(taskData.serverData, pubData);
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}

	unsigned short req_accepted = REQ_ACCEPTED;
	req_accepted = htons(req_accepted);

	//posaljemo message za publisher da je on postao Publisher
	if (!sendMessage(taskData.socket, (const char*)&req_accepted, sizeof(unsigned short)))
	{
		std::cout << "Failed to send success message to the Publisher , pubID:" << pubIdentificator << std::endl;
		removePublisher(taskData.serverData, pubData);
		closesocket(taskData.socket);
		cleanupPubDataStruct(pubData);
		free(pubData);
		free(arg);
		return;
	}
	
	std::cout << "Publisher with id has joined:" << pubIdentificator << std::endl;

	//sad pocinjemo da recivujemo messageovi od publishera
	while (true) {

		//to ensure we have empty buffer
		memset(messageToRecive, 0, sizeof(char) * DEFAULT_MESSAGE_SIZE);

		//recive message
		int bytesReceived = recv(taskData.socket, messageToRecive, DEFAULT_MESSAGE_SIZE - 1, 0);
		messageToRecive[DEFAULT_MESSAGE_SIZE - 1] = '\0';

		if (bytesReceived == SOCKET_ERROR) {
			int error = WSAGetLastError();
			std::cout << "Error occurred during recv: " << error << " at pubID:" << pubIdentificator << std::endl;
			break;
		}
		else if (bytesReceived == 0) {

			//ovde kad publisher zatavara konnekciju ili ako zelimo da shut downujemo server, onda u main thread pristupimo socket
			//koji nalazi u publisherDataStruct i tamo zatvaramo, i zbog toga ovde i thread probudi na recv i skontace da smo zatvorili 
			//socket pa thread stigne do kraja izvrsavanje

			std::cout << "Publisher connection closed, pubID:" << pubIdentificator << std::endl;
			break;
		}

		//adding the message to the subscribers queue

		//kad smo dobili message, onda moramo taj message da dodamo u subscriberDataStruct->Queue
		addMessageToSubscriberQueue(pubData, messageToRecive);
	}


	//jer imamo subscriberi koji su subscribovani na ovom publisheru, pa kad zatvorili smo konnekciju sa odredjenim publisherom
	//onda moramo svugde da izbacimo taj publisher, tj kod subscriberima moramo da deletujemo 
	removePublisher(taskData.serverData, pubData);

	//i ako smo kod shut-down-a servera onda mi dovoljno da zatvaramo publisheri
	//jer oni automatsko smanji broj pretplatu za svakog subscribera
	//i kad zatvaramo i poslednji socket za publishera
	//to garantuje da svaki subscriberHandler thread ce imati br pretplatu==0
	//pa zbog toga i te threadovi automatsko zatvaraju

	//free and cleanup
	closesocket(taskData.socket);
	cleanupPubDataStruct(pubData);
	free(pubData);
	free(arg);

	return;
}

//funkcija koji stavimo kao param u CreateThread u ServerData Init.
//Na diagramu ovo je PublisherRequestHandler
DWORD WINAPI publisherRequestHandler(LPVOID lpParam) {

	TaskData* taskData;
	sockaddr_in clientAddr;
	int clientAddrSize = sizeof(clientAddr);
	ServerDataStruct* serverData = (ServerDataStruct*)lpParam;

	//napravimo socket koji slusa konnekcije da neko zeli da bude publisher
	serverData->publiserListener = setupListenerSocket(DEFAULT_PUBLISHER_PORT);

	//ako imamo greske zatvaramo socket i return;
	if (serverData->publiserListener == INVALID_SOCKET) {
		std::cout << "Invalid socket for the Publisher Listener" << std::endl;
		closesocket(serverData->publiserListener);
		return 0;
	}

	while (true) {

		//pocnemo da prihvatimo konnekcije od publisheri
		SOCKET clientSocket = accept(serverData->publiserListener, (SOCKADDR*)&clientAddr, &clientAddrSize);

		//errorCheck
		if (clientSocket == INVALID_SOCKET) {
			int error = WSAGetLastError();
			if (error == WSAEINTR) {
				std::cout << "Socket for the Publisher Listener got closed" << std::endl;
				closesocket(clientSocket);														//and the pub listener will closed from the main
				closesocket(serverData->publiserListener);
				break;
			}
			else {
				std::cout << "Error happened when accepting a Publisher" << error << " , but we keep on going" << std::endl;
				continue;
			}
		}

		//pogledamo koliko running thread imamo u pool i ako je jednak max_publisher -> to znaci nemamo slobodne threadove u pool
		//pa ne dozvolimo da ovaj publisher da postane publisher nego zatvarmo konnekciju

		if (get_running_threads(&(serverData->PubHandlerThreadPool)) == MAX_PUBLISHER_NUM) {

			//saljemo odgovarajuci errorCode
			unsigned short err_server_full = ERR_SERVER_FULL;
			err_server_full = htons(err_server_full);
			std::cout << "No more space for publishers in the server" << std::endl;
			sendMessage(clientSocket, (const char*)&err_server_full, sizeof(unsigned short));
			closesocket(clientSocket);
			continue;
		}

		taskData = (TaskData*)malloc(sizeof(TaskData));											

		if (taskData == NULL) {
			std::cout << "Can't allocate for taskData for the publisher" << std::endl;
			closesocket(clientSocket);
			continue;
		}

		//TaskData samo da bi smo mogli da posaljemo vise param za publisherHandler
		taskData->serverData = serverData;
		taskData->socket = clientSocket;


		//sad pokrenemo Publisher Handler Thread ( to mozes da vidis na diagram)
		//posle dodavanje threadpool pocinje automatski da izvrsava publisherHandler function
		//a mi u ovom thread-u mozemo da nastavljamo da prihvatimo connekcije
		enqueue_task(&serverData->PubHandlerThreadPool, publisherHandler, taskData);

	}

	return 0;
}
