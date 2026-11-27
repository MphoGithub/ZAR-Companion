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
class ApiClient {
public:
    ApiClient();
    ~ApiClient();

private:
    double getLatestRates();

};

#endif // APICLIENT_H
