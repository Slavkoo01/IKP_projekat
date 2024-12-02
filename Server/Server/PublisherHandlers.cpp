
//implementation of the headers
//
//we will have a RequestHandler function, which we using for accepting requests from publishers
//and that handler will create a new thread when we accept a new request

//also a PublisherHandler function which will do the communication Logic between the Pub and server

//PublisherRequestHandler(Publisher Dictionary,List PubId's): called just 1, setting up a listening socket,
//after we got a connection we access the threadPool (can be inside the PublisherRequestHandler)
// 
//and creating a  PublisherHandler(Socket-we got that after accepting a request,PublisherDictionary)


//PublisherHandler: executing the basic init message, waiting for PubId, check if used
//if everything okey then init a pubDataStruct, adding to the Dic, then in while(true) reciving request

//maybe publisherHandler doesn't have to be in the header, bcs that will just be a "priv" method