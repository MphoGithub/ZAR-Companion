/* --- Utils.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef UTILS_H
#define UTILS_H

#include<iostream>
#include <nlohmann/json.hpp>

#include<cmath>
using namespace std;

using json = nlohmann::json;


class Utils {
public:
   static bool isRateValid(const json &data); 
   void validateCurl();

private:

};

#endif // UTILS_H
