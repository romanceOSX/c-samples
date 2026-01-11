//
// variadic argument sample
//
// Pretty much how to do a small logging library
//

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#define APP_LOG(category, lvl, ...) appLog(category, lvl, "[" category "] " __VA_ARGS__)

typedef enum {
    APP_LOG_LEVEL_ERROR,
    APP_LOG_LEVEL_WARN,
    APP_LOG_LEVEL_INFO,
    APP_LOG_LEVEL_DEBUG,
} AppLogLevel;

void appLogImpl(const char *cat, AppLogLevel level, const char *fmt, va_list args) {
    vfprintf(stdout, fmt, args);
}

void appLog(const char* cat, AppLogLevel level, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    // print arguments to stdout
    appLogImpl(cat, level, fmt, args);

    va_end(args);
}

int main(int argc, char *argv[])
{
    printf("Testing variadic print\n");

    APP_LOG("DID", APP_LOG_LEVEL_INFO, "Logging from here!");

    return EXIT_SUCCESS;
}
