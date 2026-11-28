/* --- ApiClient.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "ApiClient.h"

ApiClient::ApiClient()
{
    // Constructor
}

ApiClient::~ApiClient()
{
    // Destructor
}

string ApiClient::getLatestRates(const string &url)
{
    // Initialize
    CURL *curl = curl_easy_init(); // Easy handle

    // Check if initialization was successful
    if (!curl)
    {
        throw runtime_error("Failed to initialize CURL");
    }
    // response
    string response;

    // set url
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

    // tell CURL which callback function to use
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);

    // pass response to string
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // execute request
    CURLcode res = curl_easy_perform(curl);

    // if request did not succeed
    if (res != CURLE_OK)
    {
        string errorMessage = "curl_easy_perform() failed: ";
        errorMessage += curl_easy_strerror(res);

        curl_easy_cleanup(curl);
        throw runtime_error(errorMessage);
    }
    // Cleanup
    curl_easy_cleanup(curl);
    // return response
    return response;
}

size_t ApiClient::writeCallback(char *data, size_t elementSize, size_t elementCount, void *outputBuffer)
{
    const size_t totalSize = elementSize * elementCount;
    auto *buffer = static_cast<string *>(outputBuffer);
    buffer->append(data, totalSize);
    return totalSize;
}
