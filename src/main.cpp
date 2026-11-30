#include <iostream>
#include <string>
#include "../include/ApiClient.h"
using namespace std;
int main()
{
    ApiClient test;
    cout<<"Starting application..."<<endl;
    cout<<"Sending API request..."<<endl;
    string testString = test.getLatestRates("https://api.frankfurter.dev/v2/rate/eur/usd");

    cout<<testString;
    cout<<"API request completed."<<endl;
}
