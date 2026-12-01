/* --- Utils.cpp --- */

/* ------------------------------------------
author: Mpho
date: 11/26/2026
------------------------------------------ */

#include "Utils.h"



bool Utils::isRateValid(const json &data)
{
    if((data.contains("rate")) && (data["rate"].is_number()) && (data["rate"] > 0))
    {
        return true;
    }
    return false;
   
}
