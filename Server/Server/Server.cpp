#include "PublisherData.h"
#include "ThreadPool.h"
#include "Dictionary.h"
#include "List.h"

#include <iostream>
#include <string.h>

int main() {

    //maybe add all of those into a ServerDataStruct, bcs if we have to pass that then we will have a lot of param
    //and potential consistensy problems
    List PublisherIdList;
    List SubscriberIdList;
    Dictionary PublishersDictionary;
    Dictionary SubscriberDictionary;

    initialize_dictionary(&PublishersDictionary, sizeof(unsigned short), sizeof(PubDataStruct));
    initialize_dictionary(&SubscriberDictionary, sizeof(unsigned short), sizeof(SubDataStruct));
    initialize_list(&PublisherIdList, sizeof(unsigned short));
    initialize_list(&SubscriberIdList, sizeof(unsigned short));

    return 0;
}

