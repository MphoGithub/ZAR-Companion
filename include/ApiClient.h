/* --- ApiClient.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef APICLIENT_H
#define APICLIENT_H

#include <iostream>
#include <string>
#include <regex>
#include <stdexcept>
#include "Utils.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class ApiClient {
public:
    json getLatestRates(const std::string &url);
    json getHistoricalRates(const std::string &url, const std::string &base, const std::string &quote, const std::string &date);
    json getRatesBetweenDates(const std::string &url, const std::string &base, const std::string &quote,
                              const std::string &fromDate, const std::string &toDate);
    json getCurrencies(const std::string &url);

private:
    static size_t writeCallback(char *data, size_t elementSize, size_t elementCount, void *outputBuffer);
    json performRequest(const std::string &url);
};

#endif // APICLIENT_H