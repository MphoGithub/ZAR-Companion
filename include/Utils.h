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

private:

};

#endif // UTILS_H
