#include <iostream>
#include <string>
#include "../include/ApiClient.h"
using namespace std;
using json = nlohmann::json;

int main()
{
    ApiClient test;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    try
    {
        json data = test.getLatestRates("https://api.frankfurter.dev/v2/rate/zar/usd");

        if(!data.contains("rate"))
        {
            cout<<"Error: rate does not exist in object" <<endl;
            return 0;
        }

        if(!data["rate"].is_number())
        {
            cout<<"This data type can't be converted to double"<<endl;
            return false;
        }
        double rate = data["rate"];

        cout<<rate<<endl;
    }
    catch(const exception& e)
    {
        cerr << "Error "<< e.what() <<endl;
    }
    curl_global_cleanup();
    
}
