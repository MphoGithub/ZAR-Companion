/* --- ApiClient.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "ApiClient.h"


ApiClient::ApiClient() {
    // Constructor
}

ApiClient::~ApiClient() {
    // Destructor
}

string ApiClient::getLatestRates(const string &url)
{
    //Initialize
    CURL * curl = curl_easy_init(); //Easy handle

    //Check if initialization was successful
    if(!curl)
    {
        throw runtime_error("Failed to initialize CURL");
    }
    // response
    //set url
    //tell CURL which callback function to use
    //pass response to string
    //execute request
    //Check if request succeeded
    //Cleanup
    //return response
   
}

size_t ApiClient::writeCallback(char *data, size_t elementSize, size_t elementCount, void *outputBuffer)
{
    const size_t totalSize = elementSize * elementCount;
    auto *buffer = static_cast<string *>(outputBuffer);
    buffer->append(data, totalSize);
    return totalSize;

   
}
