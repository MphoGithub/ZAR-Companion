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

double ApiClient::getLatestRates()
{
    //Initialize client with base url
    return 0.0;
}

size_t ApiClient::writeCallback(char *data, size_t elementSize, size_t elementCount, void *outputBuffer)
{
    const size_t totalSize = elementSize * elementCount;
    auto *buffer = static_cast<string *>(outputBuffer);
    buffer->append(data, totalSize);
    return totalSize;
}
