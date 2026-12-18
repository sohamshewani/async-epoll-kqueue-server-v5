#ifndef NETWORK_HANDLER_H
#define NETWORK_HANDLER_H

#include "core.h"

NetworkHandler *network_handler_create(void (*handle_request)(Connection *conn));

#endif // NETWORK_HANDLER_H