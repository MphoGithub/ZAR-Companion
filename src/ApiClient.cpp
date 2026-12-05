/* --- ApiClient.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "ApiClient.h"
using namespace std;

const string BASE_URL = "https://api.frankfurter.dev/v2";
const string BASE_CURRENCY = "ZAR";
// Turns {"USD", "EUR"} into "USD,EUR"
string joinCodes(const vector<string> &codes)
{
    string joined;
    for (size_t i = 0; i < codes.size(); ++i)
    {
        if (i > 0)
        {
            joined += ",";
        }
        joined += codes[i];
    }
    return joined;
}
void requireCode(const string &code)
{
    if (!Utils::isCurrencyCodeValid(code))
    {
        throw invalid_argument("Invalid currency code: " + code);
    }
}

void requireDate(const string &date)
{
    if (!Utils::isDateFormatValid(date))
    {
        throw invalid_argument("Date must be in YYYY-MM-DD format.");
    }
}

json ApiClient::getLatestRates(const vector<string> &quotes)
{

    for (const auto &quote : quotes)
    {
        requireCode(quote);
    }

    return performRequest(BASE_URL + "/rates?base=" + BASE_CURRENCY + "&quotes=" + joinCodes(quotes));
}

// json ApiClient::getHistoricalRates(const string &url, const string &base, const string &quote, const string &date)
// {

//     if (!Utils::isDateFormatValid(date))
//     {
//         throw invalid_argument("Date must be in YYYY-MM-DD format");
//     }
//     return performRequest(url + "?base=" + base + "&quotes=" + quote + "&date=" + date);
// }

json ApiClient::getRatesBetweenDates(const string &quote, const string &fromDate, const string &toDate)
{

    requireCode(quote);
    requireDate(fromDate);
    requireDate(toDate);

    return performRequest(BASE_URL + "/rates?base=" + BASE_CURRENCY +"&quotes=" + quote +"&from=" + fromDate +"&to=" + toDate);
}

json ApiClient::getCurrencies()
{
    return performRequest(BASE_URL + "/currencies");
}

size_t ApiClient::writeCallback(char *data, size_t elementSize, size_t elementCount, void *outputBuffer)
{
    const size_t totalSize = elementSize * elementCount;
    auto *buffer = static_cast<string *>(outputBuffer);
    buffer->append(data, totalSize);
    return totalSize;
}

static void checkCurl(CURLcode code, CURL *curl, const string &action)
{
    if (code != CURLE_OK)
    {
        curl_easy_cleanup(curl);
        throw runtime_error(action + " failed: " + curl_easy_strerror(code));
    }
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
    checkCurl(curl_easy_setopt(curl, CURLOPT_URL, url.c_str()),
              curl, "curl_easy_setopt(CURLOPT_URL)");

    // tell CURL which callback function to use
    checkCurl(curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback),
              curl, "curl_easy_setopt(CURLOPT_WRITEFUNCTION)");

    // pass response to string
    checkCurl(curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response),
              curl, "curl_easy_setopt(CURLOPT_WRITEDATA)");

    // execute request
    CURLcode res = curl_easy_perform(curl);
    checkCurl(res, curl, "curl_easy_perform()");
    checkCurl(curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &statusCode),
              curl, "curl_easy_getinfo(CURLINFO_RESPONSE_CODE)");

    // if request did not succeed
    if (res != CURLE_OK)
    {
        string errorMessage = "curl_easy_perform() failed: ";
        errorMessage += curl_easy_strerror(res);

        curl_easy_cleanup(curl);
        throw runtime_error(errorMessage);
    }

    if (statusCode < 200 || statusCode >= 300)
    {
        curl_easy_cleanup(curl);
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
