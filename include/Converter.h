/* --- Converter.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */

#ifndef CONVERTER_H
#define CONVERTER_H
#include <nlohmann/json.hpp>
#include<iostream>
#include<unordered_map>
using namespace std;
using json = nlohmann::json;
class Converter {
public:
   static double convert(double amount, double exchangeRate);
   static unordered_map<string, double> convertToMultiple(double amount,json data);
private:

};

#endif // CONVERTER_H
