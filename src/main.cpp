/* --- main.cpp --- */

#include <curl/curl.h>

#include <cmath>
#include <exception>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

#include "App.h"
#include "ApiClient.h"
#include "Converter.h"
#include "Utils.h"

using namespace std;
using json = nlohmann::json;

namespace
{
int passed = 0;
int failed = 0;

void check(bool condition, const string &name)
{
    if (condition)
    {
        ++passed;
        cout << "  PASS: " << name << endl;
    }
    else
    {
        ++failed;
        cout << "  FAIL: " << name << endl;
    }
}

void section(const string &title)
{
    cout << "\n--- " << title << " ---" << endl;
}

// Decimal numbers are compared with a small tolerance, because exact equality can fail.
bool nearly(double a, double b)
{
    return fabs(a - b) < 1e-9;
}

// Returns true if the action throws invalid_argument.
bool throwsInvalidArgument(const function<void()> &action)
{
    try
    {
        action();
    }
    catch (const invalid_argument &)
    {
        return true;
    }
    catch (...)
    {
        return false;
    }
    return false;
}

void testUtils()
{
    check(Utils::isCurrencyCodeValid("USD"), "currency: USD is valid");
    check(!Utils::isCurrencyCodeValid("US"), "currency: two letters is invalid");
    check(!Utils::isCurrencyCodeValid("US1"), "currency: a digit is invalid");
    check(!Utils::isCurrencyCodeValid(""), "currency: empty text is invalid");

    check(Utils::isDateFormatValid("2026-12-04"), "date: a normal date is valid");
    check(!Utils::isDateFormatValid("2026-02-29"), "date: 2026 is not a leap year");
    check(Utils::isDateFormatValid("2024-02-29"), "date: 2024 is a leap year");
    check(Utils::isDateFormatValid("2000-02-29"), "date: 2000 is a leap year (divisible by 400)");
    check(!Utils::isDateFormatValid("1900-02-29"), "date: 1900 is not a leap year (divisible by 100)");
    check(!Utils::isDateFormatValid("2026-13-01"), "date: month 13 is invalid");
    check(!Utils::isDateFormatValid("2026/12/04"), "date: wrong separator is invalid");

    check(Utils::trim("  ZAR \n") == "ZAR", "trim: removes spaces and newlines");
    check(Utils::toUpper("usd") == "USD", "toUpper: makes letters capital");

    check(Utils::isRateValid(json{{"rate", 18.5}}), "rate: a positive number is valid");
    check(!Utils::isRateValid(json{{"rate", 0}}), "rate: zero is invalid");
    check(!Utils::isRateValid(json{{"rate", "abc"}}), "rate: text is invalid");
    check(!Utils::isRateValid(json::object()), "rate: a missing field is invalid");
}

void testConverter()
{
    check(nearly(Converter::convert(1000, 0.05), 50.0), "convert: 1000 at 0.05 is 50");

    check(nearly(Converter::calculatePercentageChange(10, 12), 20.0), "percentage: 10 to 12 is +20%");
    check(nearly(Converter::calculatePercentageChange(10, 5), -50.0), "percentage: 10 to 5 is -50%");
    check(throwsInvalidArgument([] { Converter::calculatePercentageChange(0, 5); }),
          "percentage: a zero old rate throws");

    const json rates = json::array({
        json{{"quote", "USD"}, {"rate", 0.05}},
        json{{"quote", "EUR"}, {"rate", 0.0475}}});

    check(nearly(Converter::findRate(rates, "EUR").value_or(-1), 0.0475), "findRate: finds EUR");
    check(!Converter::findRate(rates, "GBP").has_value(), "findRate: missing GBP returns nothing");

    const auto multi = Converter::convertToMultiple({"USD", "GBP"}, 1000, rates);
    check(multi.size() == 1, "convertToMultiple: only currencies with rates are returned");
    check(multi.count("USD") == 1 && nearly(multi.at("USD"), 50.0), "convertToMultiple: USD is 50");
}

// These tests check the input rules only. They fail before any network call is made.
void testApiClientChecks()
{
    ApiClient api;

    check(throwsInvalidArgument([&] { api.getLatestRates({"US1"}); }),
          "api: a bad currency code is rejected");
    check(throwsInvalidArgument([&] { api.getRatesBetweenDates("US1", "2026-11-01", "2026-12-04"); }),
          "api: a bad currency code in history is rejected");
    check(throwsInvalidArgument([&] { api.getRatesBetweenDates("USD", "2026-13-01", "2026-12-04"); }),
          "api: a bad start date is rejected");
    check(throwsInvalidArgument([&] { api.getRatesBetweenDates("USD", "2026-11-01", "2026/12/04"); }),
          "api: a bad end date is rejected");
}

// This test needs internet access. If the network is not available, it is skipped, not failed.
void testLiveNetwork()
{
    ApiClient api;
    try
    {
        const json rates = api.getLatestRates({"USD"});
        check(rates.is_array() && !rates.empty(), "live: latest USD rate was returned");

        const auto rate = Converter::findRate(rates, "USD");
        check(rate.has_value() && *rate > 0, "live: USD rate is a positive number");
    }
    catch (const exception &e)
    {
        cout << "  SKIP: network test could not run (" << e.what() << ")" << endl;
    }
}

// Runs every test and returns the number of failures.
int runTests()
{
    section("Utils");
    testUtils();

    section("Converter");
    testConverter();

    section("ApiClient input checks");
    testApiClientChecks();

    section("Live network");
    testLiveNetwork();

    cout << "\nPassed: " << passed << "   Failed: " << failed << endl;
    return failed;
}
} // namespace

int main(int argc, char **argv)
{
    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
    {
        cerr << "Could not start the networking library." << endl;
        return 1;
    }

    int exitCode = 0;

    if (argc > 1 && string(argv[1]) == "--app")
    {
        try
        {
            App app;
            app.run();
        }
        catch (const exception &e)
        {
            cerr << "Fatal error: " << e.what() << endl;
            exitCode = 1;
        }
    }
    else
    {
        exitCode = runTests() == 0 ? 0 : 1;
    }

    curl_global_cleanup();
    return exitCode;
}