//
// variadic argument sample
//
// Pretty much how to do a small logging library
//

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>

#define APP_LOG(category, lvl, ...) appLog(category, lvl, "[" category "] " __VA_ARGS__)

typedef enum {
    APP_LOG_LEVEL_ERROR,
    APP_LOG_LEVEL_WARN,
    APP_LOG_LEVEL_INFO,
    APP_LOG_LEVEL_DEBUG,
} AppLogLevel;

void appLogInit() {
    
}

typedef struct {
    void *data;
    size_t len;
} AppLogDataSlice;

typedef struct {
    AppLogDataSlice msg_slice;
} AppLwipDataArg;

void appLogLwipPrintMessage(AppLwipDataArg *arg) {
    // pbuf alloc PBUF_LINK...
    // ethernet_output(netif, ..., custom ether type...)
    printf("%s\n", arg->msg_slice.data);
}

static char msg[256] = {0};

void appLogImpl(const char *cat, AppLogLevel level, const char *fmt, va_list args) {
    // create an lwip task through tcpip_callback
    size_t written = vsprintf(msg, fmt, args);

    // pass 
    AppLwipDataArg arg = {
        .msg_slice = {
            .data = msg,
            .len = written,
        },
    };

    appLogLwipPrintMessage(&arg);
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
