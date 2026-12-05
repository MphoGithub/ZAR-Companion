/* --- Converter.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "Converter.h"

using namespace std;
using json = nlohmann::json;
double Converter::convert(double amount, double exchangeRate)
{
    return amount * exchangeRate;
}

double Converter::calculatePercentageChange(double oldRate, double newRate)
{
    if(oldRate == 0)
    {
        throw invalid_argument("Cannot calculate percentage change when old rate is zero.");
    }
    double result = (newRate - oldRate) / oldRate * 100;
    return result;
}

std::optional<double> Converter::findRate(const nlohmann::json &rates, const std::string &code)
{
     if (!rates.is_array())
    {
        return nullopt;
    }

    for (const auto &item : rates)
    {
        if (!Utils::isRateValid(item) || !item.contains("quote"))
        {
            continue;
        }
        if (item.at("quote").get<string>() == code)
        {
            return item.at("rate").get<double>();
        }
    }
    return nullopt;
}

unordered_map<string, double> Converter::convertToMultiple(const vector<string> &selectedCurrencies, double amount, const json &data)
{
    
    unordered_map<string, double> results;

    for (const auto &code : selectedCurrencies)
    {
        if (auto rate = findRate(data, code))
        {
            results[code] = convert(amount, *rate);
        }
    }
    return results;
}
