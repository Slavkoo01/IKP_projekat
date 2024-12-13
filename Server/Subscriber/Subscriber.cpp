#include "SubscriberHelpers.h"

//Global variables to manage asynchronous operations
std::atomic<bool> isRunning(true);          
SOCKET clientSocket = INVALID_SOCKET;         
unsigned short subscriberId = 0;             
char* messageToSend = (char*)malloc(sizeof(char) * DEFAULT_MESSAGE_SIZE);

// Main function
int main() {

    if (setup()) return 1;
       
    //message receiving thread
    std::thread receiveThread(receiveMessages);

    // Start the subscriber menu
    showMenu();

    // Clean up
    isRunning = false;
    closesocket(clientSocket);
    receiveThread.join();
    WSACleanup();

    return 0;
}
