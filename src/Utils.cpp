/* --- Utils.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "Utils.h"
#include<nlohmann/json.hpp>
using namespace std;
using json = nlohmann::json;
bool Utils::isRateValid(const json &data)
{
    if ((data.contains("rate")) && (data["rate"].is_number()) && (data["rate"] > 0))
    {
        return true;
    }
    return false;
}

bool Utils::isDateFormatValid(const string &date)
{
    static const regex datePattern(R"(^([0-9]{4})-(0[1-9]|1[0-2])-(0[1-9]|[12][0-9]|3[01])$)");
    smatch match;
    if (!regex_match(date, match, datePattern))
    {
        return false;
    }

    int year = stoi(match[1].str());
    unsigned month = stoi(match[2].str()); // unsigned because a month can never be negative.
    unsigned day = stoi(match[3].str());   // unsigned because a day cant be negative.

    if (month < 1 || month > 12)
    {
        return false;
    }

    static const unsigned daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    unsigned days = daysInMonth[month - 1];
    // Leap year rule: isLeapYear if:It is divisible by 400, or It's divisible by 4 and not divisible by 100.
    if (month == 2 && ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0)))
    {
        days = 29;
    }

    return day >= 1 && day <= days;
}

bool Utils::isCurrencyCodeValid(const std::string &code)
{
    if (code.size() != 3)
    {
        return false;
    }
    for (char c : code)
    {
        if (!isalpha(static_cast<unsigned char>(c)))
        {
            return false;
        }
    }
    return true;
}

std::string Utils::trim(const std::string &text)
{
    const size_t first = text.find_first_not_of(" \t\r\n"); //single tab, carriage return, or newline


    if (first == string::npos)
    {
        return ""; //if single tab, carriage return, or newline not found
    }
    const size_t last = text.find_last_not_of(" \t\r\n"); //from the end of the string backwards.
    return text.substr(first, last - first + 1);
}

std::string Utils::toUpper(std::string text)
{
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char c)
              { return static_cast<char>(toupper(c)); });
    return text;
}

string Utils::getCurrencyCodeInput(const string& prompt)
{
    string input;

    while (true)
    {
        cout << prompt;
        getline(cin, input);

        input = toUpper(trim(input));

        if (isCurrencyCodeValid(input))
        {
            return input;
        }

        cout << "Invalid currency code. Please enter a valid currency code (e.g. USD, EUR, GBP)."<< endl;
    }
}
