/* --- main.cpp --- */

#include <curl/curl.h>

#include "App.h"

int main()
{
    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
    {
        return 1;
    }

    App app;
    app.run(); // App::run() catches its own errors and shows a message.

    curl_global_cleanup();
    return 0;
}