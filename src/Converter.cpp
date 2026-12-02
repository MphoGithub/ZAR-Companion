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

unordered_map<string, double> Converter::convertToMultiple(double amount,json data)
{
    unordered_map<string,double> rateMap;
    double rate;
    string quote;

    for(const auto& item:data)
    {
        quote = item["quote"];
        rate = item["rate"];

        rateMap[quote] = convert(amount,rate);
    }
    return rateMap;
}
