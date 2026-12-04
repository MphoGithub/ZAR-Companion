/* --- Converter.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef CONVERTER_H
#define CONVERTER_H
#include <nlohmann/json.hpp>
#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>

#include "Utils.h"
using namespace std;
using json = nlohmann::json;
class Converter {
public:
   static double convert(double amount, double exchangeRate);
   double calculatePercentageChange(double oldRate, double newRate);
   static unordered_map<string, double> convertToMultiple(const vector<string> &selectedCurrencies, double amount, const json &data);
private:

};

#endif // CONVERTER_H
