/* --- ApiClient.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef APICLIENT_H
#define APICLIENT_H
#include "ApiClient.h"
#include <iostream>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
class ApiClient {
public:
    ApiClient();
    ~ApiClient();

private:
    double getLatestRates(const string &url);
    static size_t writeCallback(char* data, size_t elementSize, size_t elementCount,void *outputBuffer);

};

#endif // APICLIENT_H
