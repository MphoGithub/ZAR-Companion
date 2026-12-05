/* --- App.cpp --- */

/* ------------------------------------------
author: Mpho
date: 12/4/2026
------------------------------------------ */

#include "App.h"
using namespace std;
void App::run()
{
    displayMenu();
    handleUserChoice();
}
void App::displayMenu()
{
    cout << "====ZAR COMPANION====" << endl;
    cout << endl;

    cout << "1. Convert currency" << endl;
    cout << "2. Convert to multiple currencies" << endl;
    cout << "3. Compare historical rates" << endl;
    cout << "4. View available currencies" << endl;
    cout << "*" << endl;
    cout << "Select an option from 1-4" << endl;
}

void App::handleUserChoice()
{
    int choice;

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cerr << "Invalid input! Please enter a number." << endl;
        return;
    }

    if (choice < 0 || choice > 4)
    {
        cerr << "Invalid input! Pick an option from 0-4." << endl;
        return;
    }
    switch (choice)
    {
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
    }
}
void App::runSingleConversion()
{
    double amount;
    string quoteCurrency;

    try
    {
        cout << "\nEnter an amount in Rands (ZAR): ";

        if (!(cin >> amount))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            throw invalid_argument("Please enter a valid number.");
        }

        if (amount <= 0)
        {
            throw invalid_argument("Amount must be greater than zero.");
        }

        cout << "Enter the currency code (e.g. USD, GBP, CAD): ";
        cin >> quoteCurrency;

        quoteCurrency = Utils::getCurrencyCodeInput(
            "Enter the currency code (e.g. USD, GBP, CAD): ");

        json latestRates = api.getLatestRates(
            "https://api.frankfurter.dev/v2/rates?base=ZAR&quotes=" +
            quoteCurrency);

        if (!latestRates.is_array() || latestRates.empty())
        {
            throw runtime_error("No latest exchange rates returned.");
        }

        double exchangeRate = 0;

        for (const auto &item : latestRates)
        {
            if (item.at("quote").get<string>() == quoteCurrency &&
                Utils::isRateValid(item))
            {
                exchangeRate = item.at("rate").get<double>();
                break;
            }
        }

        if (exchangeRate == 0)
        {
            throw runtime_error(
                "Exchange rate not found for " + quoteCurrency + ".");
        }

        double converted = converter.convert(amount, exchangeRate);

        cout << fixed << setprecision(2);

        cout << "\nConversion result:" << endl;
        cout << "R" << amount << " = "
             << converted << " " << quoteCurrency << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}

void App::runMultipleConversion()
{
    double amount;
    int numberOfCurrencies;
    vector<string> selectedCurrencies;

    try
    {
        cout << "Enter an amount in Rands (ZAR): ";
        cin >> amount;

        if (amount <= 0)
        {
            throw invalid_argument("Amount must be greater than zero.");
        }

        cout << "How many currencies would you like to convert to? ";
        cin >> numberOfCurrencies;

        if (numberOfCurrencies <= 0)
        {
            throw invalid_argument("You must select at least one currency.");
        }

        // Remove the leftover newline before using getline()
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Collect the currency codes
        for (int i = 0; i < numberOfCurrencies; )
        {
            cout << "\nCurrency " << i + 1 << " of "
                 << numberOfCurrencies << endl;

            string currency = Utils::getCurrencyCodeInput(
                "Enter currency code (e.g. USD, EUR, GBP): "
            );

            // Prevent the same currency from being entered twice
            if (find(selectedCurrencies.begin(),
                     selectedCurrencies.end(), currency)
                != selectedCurrencies.end())
            {
                cout << "You have already selected " << currency
                     << ". Please choose another currency." << endl;
                continue;
            }

            selectedCurrencies.push_back(currency);
            i++;
        }

        // Build the quotes part of the API URL
        string quotes;

        for (size_t i = 0; i < selectedCurrencies.size(); i++)
        {
            if (i > 0)
            {
                quotes += ",";
            }

            quotes += selectedCurrencies[i];
        }

        string url =
            "https://api.frankfurter.dev/v2/rates?base=ZAR&quotes="
            + quotes;

        // Fetch the latest exchange rates
        json latestRates = api.getLatestRates(url);

        if (!latestRates.is_array() || latestRates.empty())
        {
            throw runtime_error("No exchange rates were returned.");
        }

        // Convert the amount into the selected currencies
        unordered_map<string, double> results =
            converter.convertToMultiple(
                selectedCurrencies,
                amount,
                latestRates
            );

        // Display the results
        cout << "\n===== CURRENCY CONVERSION RESULTS =====" << endl;
        cout << fixed << setprecision(2);

        cout << "ZAR Amount: R" << amount << endl;
        cout << "---------------------------------------" << endl;

        for (const string& currency : selectedCurrencies)
        {
            auto result = results.find(currency);

            if (result != results.end())
            {
                cout << currency << ": "
                     << result->second << endl;
            }
            else
            {
                cout << currency
                     << ": Exchange rate unavailable." << endl;
            }
        }

        cout << "=======================================" << endl;
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}
