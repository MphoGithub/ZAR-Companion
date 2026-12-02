/* --- Utils.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "Utils.h"
using namespace std;

bool Utils::isRateValid(const json &data)
{
    if((data.contains("rate")) && (data["rate"].is_number()) && (data["rate"] > 0))
    {
        return true;
    }
    return false;
   
}

bool Utils::isDateFormatValid(const string &date)
{
    static const regex datePattern(R"(\d{4}-\d{2}-\d{2})");
    return regex_match(date, datePattern);
}
