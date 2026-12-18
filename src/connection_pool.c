#include "core.h"
#include <stdbool.h>

ConnectionPool *connection_pool_create(int size) {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->connections = (Connection *)calloc(size, sizeof(Connection));
    pool->size = size;
    pool->next_index = 0;
    return pool;
}

Connection *connection_pool_get(ConnectionPool *pool) {
    if (pool->next_index < pool->size) {
        Connection *conn = &pool->connections[pool->next_index];
        conn->buffer = (char *)malloc(pool->buffer_size);
        conn->buffer_size = 4096;
        conn->buffer_pos = 0;
        conn->state = 0;
        pool->next_index++;
        return conn;
    }
    return NULL;
}

void connection_pool_release(ConnectionPool *pool, Connection *conn) {
    if (conn->buffer != NULL) {
        free(conn->buffer);
    }
    conn->buffer = NULL;
    conn->buffer_size = 0;
    conn->buffer_pos = 0;
    conn->state = 0;
    pool->next_index--;
}

