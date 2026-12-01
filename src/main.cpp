#include <iostream>
#include <string>
#include "../include/ApiClient.h"
#include "Utils.h"
using namespace std;
using json = nlohmann::json;

int main()
{
    ApiClient test;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    try
    {
        json data = test.getLatestRates("https://api.frankfurter.dev/v2/rate/zar/usd");
        double rate = data["rate"]; 

        if(Utils::isRateValid(data))
        {

            cout<<rate<<endl;
        }
        else
        {
            cerr<<"Rate is invalid"<<endl;
        }
        

    }
    catch(const exception& e)
    {
        cerr << e.what() <<endl;
    }
    curl_global_cleanup();
    
}
