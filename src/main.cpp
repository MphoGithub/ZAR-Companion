#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

#include "../include/ApiClient.h"
#include "Utils.h"
#include "Converter.h"

using namespace std;
using json = nlohmann::json;

int main()
{
    ApiClient api;
    Converter converter;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    try
    {
        cout << fixed << setprecision(2);

        // TEST 1: Convert one amount using the latest USD rate
        cout << "\n--- Single Conversion Test ---" << endl;

        json latestRates = api.getLatestRates(
            "https://api.frankfurter.dev/v2/rates?base=ZAR&quotes=USD,EUR,GBP"
        );

        if (!latestRates.is_array() || latestRates.empty())
        {
            throw runtime_error("No latest exchange rates returned.");
        }

        double usdRate = 0;

        for (const auto& item : latestRates)
        {
            if (item.at("quote") == "USD" && Utils::isRateValid(item))
            {
                usdRate = item.at("rate").get<double>();
                break;
            }
        }

        if (usdRate == 0)
        {
            throw runtime_error("USD rate not found.");
        }

        double converted = converter.convert(1000, usdRate);

        cout << "R1000 = $" << converted << endl;


        // TEST 2: Convert to multiple currencies
        cout << "\n--- Multiple Currency Test ---" << endl;

        vector<string> selectedCurrencies = {"USD", "EUR"};

        auto results = converter.convertToMultiple(
            selectedCurrencies,
            1000,
            latestRates
        );

        for (const auto& result : results)
        {
            cout << result.first << ": " << result.second << endl;
        }


        // TEST 3: Calculate percentage change using historical rates
        cout << "\n--- Percentage Change Test ---" << endl;

        json historicalRates = api.getRatesBetweenDates(
            "https://api.frankfurter.dev/v2/rates",
            "ZAR",
            "USD",
            "2026-11-01",
            "2026-12-04"
        );

        if (!historicalRates.is_array() || historicalRates.size() < 2)
        {
            throw runtime_error("Not enough historical rates returned.");
        }

        double oldRate = historicalRates.front().at("rate").get<double>();
        double newRate = historicalRates.back().at("rate").get<double>();

        double percentage = converter.calculatePercentageChange(
            oldRate,
            newRate
        );

        cout << "Old rate: " << oldRate << endl;
        cout << "New rate: " << newRate << endl;
        cout << "Percentage change: " << percentage << "%" << endl;
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
    }

    curl_global_cleanup();

    return 0;
}