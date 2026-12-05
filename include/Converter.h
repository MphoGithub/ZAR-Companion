/* --- Converter.h --- */

/* ------------------------------------------
Author: Mpho
Date: 11/26/2026
------------------------------------------ */
/* --- Converter.h --- */

#ifndef CONVERTER_H
#define CONVERTER_H

#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>


#include "Utils.h"

class Converter
{
public:
   static double convert(double amount, double exchangeRate);
   static double calculatePercentageChange(double oldRate, double newRate);

   static std::optional<double> findRate(const nlohmann::json &rates, const std::string &code);

   static std::unordered_map<std::string, double> convertToMultiple(
       const std::vector<std::string> &selectedCurrencies,
       double amount,
       const nlohmann::json &rates);
};

#endif // CONVERTER_H
