/* --- Utils.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef UTILS_H
#define UTILS_H

#include<iostream>
#include <string>
#include <nlohmann/json.hpp>
#include <regex>
#include <string>
#include<algorithm>


class Utils
{
public:
    static bool isRateValid(const nlohmann::json &data);
    static bool isDateFormatValid(const std::string &date);
    static bool isCurrencyCodeValid(const std::string &code);

    static std::string trim(const std::string &text);
    static std::string toUpper(std::string text);

    static std::string getCurrencyCodeInput(const std::string &prompt);
};

#endif // UTILS_H


