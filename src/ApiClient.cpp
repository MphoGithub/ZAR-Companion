/* --- ApiClient.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "ApiClient.h"

json ApiClient::getLatestRates(const string &url)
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
    int statusCode = 0;

    // set url
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

    // tell CURL which callback function to use
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);

    // pass response to string
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // execute request
    CURLcode res = curl_easy_perform(curl);
    curl_easy_getinfo(curl,CURLINFO_RESPONSE_CODE,&statusCode);
    curl_easy_cleanup(curl);

    // if request did not succeed
    if (res != CURLE_OK)
    {
        string errorMessage = "curl_easy_perform() failed: ";
        errorMessage += curl_easy_strerror(res);

        curl_easy_cleanup(curl);
        throw runtime_error(errorMessage);
    }

    if(statusCode < 200 || statusCode >= 300)
    {
        throw runtime_error("HTTP error: " + to_string(statusCode));
    }
    // Cleanup
    curl_easy_cleanup(curl);
   
    try
    {
        return json::parse(response);
    }
    catch (const json::parse_error &e)
    {
        throw runtime_error(string("JSON parse error: ") + e.what());
    }
}

size_t ApiClient::writeCallback(char *data, size_t elementSize, size_t elementCount, void *outputBuffer)
{
    const size_t totalSize = elementSize * elementCount;
    auto *buffer = static_cast<string *>(outputBuffer);
    buffer->append(data, totalSize);
    return totalSize;
}
