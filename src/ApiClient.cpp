/* --- ApiClient.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "ApiClient.h"

json ApiClient::getLatestRates(const string &url)
{
   return performRequest(url);
}

json ApiClient::getHistoricalRates(const string &url,const string &base,const string &quote,const string &date)
{
    {
    if (!regex_match(date, regex(R"(\d{4}-\d{2}-\d{2})")))
    {
        throw invalid_argument("Date must be in YYYY-MM-DD format");
    }
    return performRequest(url + "?base=" + base + "&quotes=" + quote  + "&date=" + date);
}
}

size_t ApiClient::writeCallback(char *data, size_t elementSize, size_t elementCount, void *outputBuffer)
{
    const size_t totalSize = elementSize * elementCount;
    auto *buffer = static_cast<string *>(outputBuffer);
    buffer->append(data, totalSize);
    return totalSize;
}

json ApiClient::performRequest(const string &url)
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
    long statusCode = 0;

    // set url
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

    // tell CURL which callback function to use
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);

    // pass response to string
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // execute request
    CURLcode res = curl_easy_perform(curl);
    curl_easy_getinfo(curl,CURLINFO_RESPONSE_CODE,&statusCode);
    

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
