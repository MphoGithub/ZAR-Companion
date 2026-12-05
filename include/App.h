/* --- App.h --- */

/* ------------------------------------------
Author: Mpho
Date: 12/4/2026
------------------------------------------ */

#ifndef APP_H
#define APP_H

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <stdexcept>
#include "Converter.h"
#include "ApiClient.h"


class App {
public:
    void run();
private:
    ApiClient api;
    Converter converter;
    bool running = true;
    void displayMenu();
    void handleUserChoice();
    void displayCurrencies();
    
    void runSingleConversion();
    void runMultipleConversion();
    void runHistoricalComparison();


};

#endif // APP_H
