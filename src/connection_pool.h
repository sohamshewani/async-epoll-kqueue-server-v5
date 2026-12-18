#ifndef CONNECTION_POOL_H
#define CONNECTION_POOL_H

#include "core.h"

ConnectionPool *connection_pool_create(int size);
Connection *connection_pool_get(ConnectionPool *pool);
void connection_pool_release(ConnectionPool *pool, Connection *conn);

#endif // CONNECTION_POOL_H