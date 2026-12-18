#include "core.h"
#include <stdbool.h>

NetworkHandler *network_handler_create(void (*handle_request)(Connection *conn)) {
    NetworkHandler *handler = (NetworkHandler *)malloc(sizeof(NetworkHandler));
    handler->handle_request = handle_request;
    return handler;
}

