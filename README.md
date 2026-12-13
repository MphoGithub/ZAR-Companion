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

## Building

From the project root, run:

```bash
make
```

The executable is saved in the `output` folder: `output/main` on Linux and macOS, or `output\main.exe` on Windows.

| Command | What it does |
|---------|--------------|
| `make` | Builds the app. |
| `make run` | Builds the app (if needed) and starts it. |
| `make clean` | Deletes the object files, dependency files and the executable from the `output` folder. |

The build uses `g++` with `-std=c++17 -Wall -Wextra -g`, so you will see warnings if something looks wrong.

## Running the app

On Windows:

```powershell
output\main.exe
```

On Linux or macOS:

```bash
./output/main
```

Choose a number from the menu and follow the prompts. Enter `0` to exit.

## Running the tests

Plain `make` does not build the tests. Build them with their own target, then run them.

On Linux or macOS:

```bash
make output/zar_tests
./output/zar_tests
```

On Windows:

```powershell
make output/zar_tests.exe
output\zar_tests.exe
```

The tests cover:

- Currency code, date and rate checks.
- Conversion and percentage change calculations.
- Input checks for the API client. These run without contacting the internet.
- A live network test. If there is no internet connection, this test is skipped, not failed.

At the end, the tests show how many passed and how many failed.

## How it works

### Exchange rates

All rates use ZAR as the base currency. Each rate tells you how many units of a foreign currency one Rand buys. To convert, the app multiplies your amount by that rate:

```text
converted amount = Rands × rate
```

### Historical comparison

You enter a currency code and two dates in `YYYY-MM-DD` format. The start date must not be after the end date. The app uses the first and last rates in that period and works out the percentage change:

```text
percentage change = (end rate − start rate) / start rate × 100
```

## Input rules

- **Amount:** must be a number greater than zero.
- **Currency code:** must be three letters, such as `USD`. Lower-case letters are changed to capitals. `ZAR` cannot be chosen, because it is the base currency.
- **Multiple conversions:** the same currency cannot be picked twice.
- **Dates:** must be real calendar dates in `YYYY-MM-DD` format. Leap years are handled correctly.

## Known limitations

- The app needs an internet connection to get rates.
- The rates are reference rates, not the rates you would get at a bank or exchange. Bank fees and spreads are not included.
- The historical comparison only looks at the first and last rates in the period. It does not show what happened in between.
- If no rate is returned for a currency, the app shows "Exchange rate unavailable" for it.

## Author

**Mpho**
