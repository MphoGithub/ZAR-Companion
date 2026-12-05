/* --- App.cpp --- */

/* ------------------------------------------
author: Mpho
date: 12/4/2026
------------------------------------------ */

/* --- App.cpp --- */

#include "App.h"
#include "Converter.h"
#include "Utils.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;
using json = nlohmann::json;

//Anonymous the helper functions private to this file
namespace
{
// Reads one line from the user and removes spaces around it.
string askLine(const string &prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line))
    {
        throw runtime_error("No more input.");
    }
    return Utils::trim(line);
}

// Reads an amount in Rands. Must be a number greater than zero.
double askAmount()
{
    const string text = askLine("Enter an amount in Rands (ZAR): ");

    double amount = 0;
    try
    {
        amount = stod(text);
    }
    catch (const exception &)
    {
        throw invalid_argument("Please enter a valid number.");
    }

    if (amount <= 0)
    {
        throw invalid_argument("Amount must be greater than zero.");
    }
    return amount;
}

// Reads a currency code that is not ZAR (ZAR is the base currency).
string askForeignCode(const string &prompt)
{
    while (true)
    {
        const string code = Utils::getCurrencyCodeInput(prompt);
        if (code != "ZAR")
        {
            return code;
        }
        cout << "ZAR is the base currency. Please choose a different currency." << endl;
    }
}

// Reads a date and asks again until it is in YYYY-MM-DD format.
string askDate(const string &prompt)
{
    while (true)
    {
        const string date = askLine(prompt);
        if (Utils::isDateFormatValid(date))
        {
            return date;
        }
        cout << "Date must be in YYYY-MM-DD format." << endl;
    }
}
} // namespace

void App::run()
{
    try
    {
        // Stop when the user chooses 0, or when the input is closed.
        while (running && cin)
        {
            displayMenu();
            handleUserChoice();
        }
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
    cout << "Thank you for using ZAR Companion. Goodbye!" << endl;
}

void App::displayMenu()
{
    cout << "\n==== ZAR COMPANION ====" << endl;
    cout << "1. Convert currency" << endl;
    cout << "2. Convert to multiple currencies" << endl;
    cout << "3. Compare historical rates" << endl;
    cout << "4. View available currencies" << endl;
    cout << "0. Exit" << endl;
}

void App::handleUserChoice()
{
    const string text = askLine("Select an option from 0-4: ");

    int choice = 0;
    try
    {
        choice = stoi(text);
    }
    catch (const exception &)
    {
        cerr << "Invalid input! Please enter a number from 0-4." << endl;
        return;
    }

    switch (choice)
    {
    case 0:
        running = false;
        break;
    case 1:
        runSingleConversion();
        break;
    case 2:
        runMultipleConversion();
        break;
    case 3:
        runHistoricalComparison();
        break;
    case 4:
        displayCurrencies();
        break;
    default:
        cerr << "Invalid input! Pick an option from 0-4." << endl;
        break;
    }
}

void App::runSingleConversion()
{
    try
    {
        const double amount = askAmount();
        const string code = askForeignCode("Enter the currency code (e.g. USD, GBP, CAD): ");

        const json rates = api.getLatestRates({code});

        const auto rate = Converter::findRate(rates, code);
        if (!rate)
        {
            throw runtime_error("Exchange rate not found for " + code + ".");
        }

        cout << fixed << setprecision(2);
        cout << "\nConversion result:" << endl;
        cout << "R" << amount << " = " << Converter::convert(amount, *rate) << " " << code << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}

void App::runMultipleConversion()
{
    try
    {
        const double amount = askAmount();

        const int count = stoi(askLine("How many currencies would you like to convert to? "));
        if (count <= 0)
        {
            throw invalid_argument("You must select at least one currency.");
        }

        vector<string> selected;
        while (static_cast<int>(selected.size()) < count)
        {
            cout << "\nCurrency " << selected.size() + 1 << " of " << count << endl;
            const string code = askForeignCode("Enter currency code (e.g. USD, EUR, GBP): ");

            // Stop the same currency being chosen twice.
            if (find(selected.begin(), selected.end(), code) != selected.end())
            {
                cout << "You have already selected " << code << ". Please choose another." << endl;
                continue;
            }
            selected.push_back(code);
        }

        const json rates = api.getLatestRates(selected);
        const unordered_map<string, double> results =
            Converter::convertToMultiple(selected, amount, rates);

        cout << "\n===== CURRENCY CONVERSION RESULTS =====" << endl;
        cout << fixed << setprecision(2);
        cout << "ZAR Amount: R" << amount << endl;
        cout << "---------------------------------------" << endl;

        for (const auto &code : selected)
        {
            cout << code << ": ";
            const auto it = results.find(code);
            if (it != results.end())
            {
                cout << it->second << endl;
            }
            else
            {
                cout << "Exchange rate unavailable." << endl;
            }
        }
        cout << "=======================================" << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}

void App::runHistoricalComparison()
{
    try
    {
        const string code = askForeignCode("Enter the currency code to compare (e.g. USD): ");
        const string from = askDate("Start date (YYYY-MM-DD): ");
        const string to = askDate("End date (YYYY-MM-DD): ");

        // Dates in YYYY-MM-DD format sort correctly as plain text.
        if (from > to)
        {
            throw invalid_argument("The start date must be before the end date.");
        }

        const json rates = api.getRatesBetweenDates(code, from, to);

        if (!rates.is_array() || rates.size() < 2)
        {
            throw runtime_error("Not enough historical rates were returned for that period.");
        }

        // Use the first and last entries as the start and end of the period.
        const json &first = rates.front();
        const json &last = rates.back();

        const double oldRate = first.at("rate").get<double>();
        const double newRate = last.at("rate").get<double>();
        const double change = Converter::calculatePercentageChange(oldRate, newRate);

        cout << "\n===== HISTORICAL COMPARISON (ZAR to " << code << ") =====" << endl;
        cout << fixed << setprecision(4);
        cout << "Rate on " << first.at("date").get<string>() << ": " << oldRate << endl;
        cout << "Rate on " << last.at("date").get<string>() << ": " << newRate << endl;
        cout << fixed << setprecision(2);
        cout << "Percentage change: " << change << "%" << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}

void App::displayCurrencies()
{
    try
    {
        const json currencies = api.getCurrencies();

        if (!currencies.is_array())
        {
            throw runtime_error("Unexpected format for the currency list.");
        }

        cout << "\n===== AVAILABLE CURRENCIES =====" << endl;
        for (const auto &item : currencies)
        {
            
            if (item.is_object() && item.contains("iso_code") && item.contains("name"))
            {
                cout << item.at("iso_code").get<string>() << " - "
                     << item.at("name").get<string>() << endl;
            }
            else
            {
                cout << item.dump() << endl;
            }
        }
        cout << "================================" << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}