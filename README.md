# ZAR Companion

ZAR Companion is a simple console app, written in C++, that helps you see how South African Rand (ZAR) compares to other currencies. You can:

- Convert Rands to a foreign currency.
- Convert Rands to several currencies at once.
- See how a currency's rate has moved over a period of time.
- View the list of currencies you can use.

Live exchange rates come from the Frankfurter API, so an internet connection is needed.

## Features 

When you start the app, you see this menu

<img width="471" height="219" alt="Start" src="https://github.com/user-attachments/assets/ac2d21e6-bae0-4dd6-ab60-6de01a2e5633" />

| Option | What it does                                                                                          |
|--------|-------------------------------------------------------------------------------------------------------|
|1. Convert Currency                  | Converts an amount in Rands to one currency, using the latest rate.      |
|2. Convert to multiple currencies    | Converts an amount in Rands to several currencies in one go.             |
|3. Compare historical rates          | Shows the rate on a start date and an end date, and the percentage       | 
|                                     | change between them.                                                     |
|4. View available currencies         | Lists the currency codes and names the API supports.                     |
|5. Exit                              | Exit the app                                                             |

### Example
 Select an option from 0-4: 1  
 
 Enter an amount in Rands (ZAR): 1000  
 
 Enter the currency code (e.g. USD, GBP, CAD): USD  
 
 Conversion result:  
 R1000.00 = <amount in USD> USD

## Project Structure 

zar-companion/
├── include/     Header files (.h)
├── src/         Source files (.cpp)
├── tests/       Test program (test_main.cpp)
├── output/      Build files and executables (created when you build)
├── lib/         Extra libraries (the Makefile does not use this folder at the moment)
├── .vscode/     VS Code settings
└── Makefile     Build instructions

## Main components
- ApiClient: Sends requests to the Frankfurter API and reads the replies.
- App: Shows the menu and handles what the user types.
- Converter: Does the maths for conversions, rates and percentage changes.
- Utils: Checks currency codes, dates and rates, and tidies up text.
- main.cpp: Starts up the networking library and runs the app.

# Requirements
- g++ with C++17 support (MinGW on Windows).
  make, to build the project.
- libcurl development files, plus pkg-config. The Makefile uses pkg-config to find libcurl.
- nlohmann/json headers. The Makefile only looks in the include folder, so the headers must be installed where the compiler can find them (for example, /usr/include/   nlohmann on Linux).
- An internet connection to get live rates.
