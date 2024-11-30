#include "PublisherData.h"
#include "ThreadPool.h"
#include "List.h"

#include <iostream>
#include <string.h>



// Example of using List with Student struct
int main() {
    
    //Init the Dic<pubID,pubDataStruct> //to be able to the subHandlerThread, can check if we got that publisher, and add to the
    // 
    //Init List for PubID's, and for SubID's, from PubID's at the end we will get the pubID, then accessing the Dic<..> and closing the sockets
    // like that we will be sure that pubHandlers got executed to the end
    // inside the pubHandlers, they will decrement the subscriptionNumbers of the subDataStuct, and when they will get 0
    // then the semaphore will wake up the subThreads, and they will also close the sockets, and finish the threads
    //like that the all threads will finish their jobs
    // the 
    //the 
    return 0;
}


//Method1
