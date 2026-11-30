/* --- ApiClient.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef APICLIENT_H
#define APICLIENT_H
#include <iostream>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;
class ApiClient {
public:
    json getLatestRates(const string &url);
    // json getJSON(const string &url);

private:
    static size_t writeCallback(char* data, size_t elementSize, size_t elementCount,void *outputBuffer);

};

#endif // APICLIENT_H
