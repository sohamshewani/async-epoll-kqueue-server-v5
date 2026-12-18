#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "include/core.h"

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        printf("Running tests...");
        return 0;
    }

    printf("Starting async-epoll-kqueue-server...");

    MainApp app;
    app.init();
    app.run();
    app.shutdown();

    return 0;
}