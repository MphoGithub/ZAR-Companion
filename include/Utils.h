/* --- Utils.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef UTILS_H
#define UTILS_H

#include<iostream>
#include<chrono> //for dates, times, years, months and days
#include<regex>
#include <nlohmann/json.hpp>

#include<cmath>


using json = nlohmann::json;


class Utils {
public:
   static bool isRateValid(const json &data); 
   static bool isDateFormatValid(const std:: string& date);
   static bool isCurrencyCodeValid(const std::string &code);

   static std::string trim(const std::string &text);
   static std::string toUpper(std::string text);
   static std::string jsonToText(const json &value);

   static std::vector<std::string> parseCurrencyList(const std::string &line);



private:

};

#endif // UTILS_H
