#include <iostream>
#include <string>
#include "../include/ApiClient.h"
#include "Utils.h"
#include "Converter.h"
#include<iomanip>
using namespace std;
using json = nlohmann::json;

int main()
{
    ApiClient test;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    try
    {
        json latest = test.getLatestRates("https://api.frankfurter.dev/v2/rate/zar/usd");
        double latestRate = latest["rate"]; 

        if(Utils::isRateValid(latest))
        {

            cout<<latestRate<<endl;
        }
        else
        {
            cerr<<"Rate is invalid"<<endl;
        }
        json historical= test.getHistoricalRates("https://api.frankfurter.dev/v2/rates","ZAR","USD","1999-04-01");
        double historicalRate = historical[0]["rate"];

        if(historical.is_array() && !historical.empty())
        {
            cout<<historicalRate<<endl;
        }
        else{
            cerr<<"Rate is invalid"<<endl;
        }
        
    }
    catch(const exception& e)
    {
        cerr << e.what() <<endl;
    }
    curl_global_cleanup();

    
}
