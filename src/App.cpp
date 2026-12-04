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
}
void App::displayMenu()
{
    cout << "====ZAR COMPANION====" << endl;
    cout << endl;

    cout << "1. Convert currency" << endl;
    cout << "2. Convert to multiple currencies" << endl;
    cout << "3. Compare historical rates" << endl;
    cout << "4. View available currencies" << endl;
    cout<<"*"<<endl;
    cout << "Select an option from 1-4" << endl;
}

void App::handleUserChoice()
{
    int choice;

    if (!choice >= 1 || choice <= 4)
    {
        
        cin >> choice;
    }
    else
    {
        cerr << "Invalid input! - Pick an option from 1-4" << endl;
        return;
    }
    switch (choice)
    {
    case 1:
        runSingleConversion();
        break;

    default:
        break;
    }
}

void App::runSingleConversion()
{
    double amount;
    string quoteCurrency;
    cout << "Enter an amount in Rands(ZAR):" << endl;
    cin >> amount;
    if (amount <= 0)
    {
        throw invalid_argument("Amount must be greater than zero.");
    }
    cout << "Enter the code of the currency you want to convert to (e.g USD,GBP,CAD)" << endl;
    cin >> quoteCurrency;
    try
    {

        json latestRates = api.getLatestRates(
            "https://api.frankfurter.dev/v2/rates?base=ZAR&quotes=" + quoteCurrency);

        if (!latestRates.is_array() || latestRates.empty())
        {
            throw runtime_error("No latest exchange rates returned.");
        }
        double exchangeRate = 0;

        for (const auto &item : latestRates)
        {
            if (item.at("quote") == quoteCurrency && Utils::isRateValid(item))
            {
                exchangeRate = item.at("rate").get<double>();
                break;
            }
        }

        double converted = converter.convert(amount, exchangeRate);

        cout << "R" << amount << " = "<< converted << " " << quoteCurrency << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}

void App::runMultipleConversion()
{
    vector<string> selectedCurrencies;
}
