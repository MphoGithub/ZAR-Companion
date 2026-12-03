/* --- Converter.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "Converter.h"


double Converter::convert(double amount, double exchangeRate)
{
    return amount * exchangeRate;
}

unordered_map<string, double> Converter::convertToMultiple(const vector<string> &selectedCurrencies, double amount, const json &data)
{
    unordered_map<string,double> rateMap;
   
   

    for(const auto& item:data)
    {
        if(Utils::isRateValid(data))
        {
            continue;
        }
        string quote = item.at("quote").get<string>();
        double rate = item.at("rate").get<double>();
        // compare the currency selected by the user and the "quote" value in each JSON object.
        if(find(selectedCurrencies.begin(), selectedCurrencies.end(), quote) != selectedCurrencies.end())
        {
            rateMap[quote] = convert(amount,rate);
        }
    }
    return rateMap;
}
