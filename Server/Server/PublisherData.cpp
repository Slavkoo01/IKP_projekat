#include "PublisherData.h"  
#include <iostream>
#include <iostream>

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"
bool compareSubscribers(void* sub1, void* sub2) {

    if  (((SubDataStruct*)sub1)->subIdentificator == *((unsigned short*)sub2)) {
        return true;
    }
    else {
        return false;
    }
}

// Initialize the PubDataStruct
void initializePubDataStruct(PubDataStruct* pubData, unsigned short publisherId, unsigned short maxSubscribers, SOCKET socket){

    //socket treba da bi smo mogli da zaustavimo thread iz main-a,
    //jer ako iz main-a zatvorimo socket, onda u publisherHandlerThread mi izvrsimo svoj posao
    pubData->socket = socket;
    //max subscriberNumber
    pubData->maxSubscribers = maxSubscribers;
    //Identificator publisheri
    pubData->publisherIdentificator = publisherId;     
    //kriticna sekcija
    InitializeCriticalSection(&pubData->criticalSection);

    //imamo listu pokazivaca za subscriberData struct,
    //jer ako Subscriber zeli da subscribuje, on ce imati svoj SubDataStruct, pa on doda pokazivac na subDataStruct ovde,
    //pa mi u publisherHandler Thread-u kad dobijemo message, onda immao pokazivace na svakom subscriber-a pa mozemo message
    //da dodamo u Queue koji nalazi u subDataStruct
    initialize_list(&(pubData->subscribersList), sizeof(SubDataStruct*));
}

//Deletes all the allocated stuff



// Add a subscriber (if there is space)
bool addSubscriber(PubDataStruct* pubData, unsigned short subscriberId, SubDataStruct* subData) {  


    //kad subscriberHandler thread dobije zahtev da on zeli da napravi subscription
    //onda subscriberHandler pomocu id-a i pubDictionary nalazi PubDataStruct i proba da izvrsi pretplatu
    //ako je ovo true onda izvrsimo dodavnje publisherID unutar SubDataStruct
    EnterCriticalSection(&pubData->criticalSection);

    if ((unsigned short)get_size(&(pubData->subscribersList)) < pubData->maxSubscribers) {

        if (contains_data(&(pubData)->subscribersList, &subscriberId, compareSubscribers)) {        
            LeaveCriticalSection(&pubData->criticalSection);
            return false;                                            
        }

        push_front(&(pubData->subscribersList), (void*)subData);    //we added our pointer to the struct
        LeaveCriticalSection(&pubData->criticalSection);
        return true;  
    }

    LeaveCriticalSection(&pubData->criticalSection);
    return false;  
}

// Remove a subscriber (decrement count and clear the subscriber data)
/*
void printsubList(void* data) {
    SubDataStruct* subData = (SubDataStruct*)data;  // Cast the void* to SubDataStruct*
    if (subData) {
        // Print the subIdentificator for the current subscriber
        std::cout << "Subscriber ID: " << subData->subIdentificator << std::endl;
    }
}
*/
//sending our message to the subscribers
void addMessageToSubscriberQueue(PubDataStruct* pubData, const char* message) {

    
    //display_list(&pubData->subscribersList, printsubList);
    EnterCriticalSection(&pubData->criticalSection);
    ListNode* currentNode = pubData->subscribersList.head;
    SubDataStruct* temp;
    //iteriramo preko svakog subscribera koji imamo u publisherDataStruct, jer kad oni connectuje na server onda dodaju svoj pointer ovde u pubDataStruct
    while (currentNode) {
        temp = (SubDataStruct*)currentNode->data;
        std::cout << "subData ID: " << std::endl;
       // std::cout << temp->subIdentificator << std::endl;
        std::cout << "kek2" << std::endl;
        std::cout << "Address: " << std::endl;
        std::cout << temp << std::endl;

        //enqueue(&(temp->messageQueue), &message);
        //i za svakog subscribera u queue dodamo message koji smo dobili u pbulisherHandler-u
        pushMessage((SubDataStruct*)(currentNode->data), message);                          //Adding the message
        currentNode = currentNode->next;
    }
    LeaveCriticalSection(&pubData->criticalSection);
}

// Get the current number of subscribers
unsigned short getCurrentSubscribers(PubDataStruct* pubData) {
    EnterCriticalSection(&pubData->criticalSection);
    unsigned short count =(unsigned short) get_size(&(pubData->subscribersList));
    LeaveCriticalSection(&pubData->criticalSection);
    return count;
}

#include "PublisherData.h"  

//not to add to the Header file,bcs that function used only isnide that method so we should keep it "private"


// Initialize the PubDataStruct

//Deletes all the allocated stuff
void cleanupPubDataStruct(PubDataStruct* pubData) {
    pubData->socket = NULL;
    ListNode* currentNode = pubData->subscribersList.head;

    while (currentNode) {
        removePublisherId(((SubDataStruct*)(currentNode)), (pubData->publisherIdentificator));
        currentNode = currentNode->next;
    }
    clear_list(&(pubData->subscribersList));
    DeleteCriticalSection(&pubData->criticalSection);
}

// Add a subscriber (if there is space)


// Remove a subscriber (decrement count and clear the subscriber data)
void removeSubscriber(PubDataStruct* pubData, unsigned short subscriberId) {
    
    EnterCriticalSection(&pubData->criticalSection);

    //ovo jeste metod koji obrisuje pokazivac na subscriberDatasrtuct u publisherDataStruct


    remove_data(&(pubData->subscribersList), (void*)subscriberId, compareSubscribers);
    LeaveCriticalSection(&pubData->criticalSection);
}

//sending our message to the subscribers


// Get the current number of subscribers

