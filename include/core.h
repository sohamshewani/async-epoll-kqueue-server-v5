#ifndef CORE_H
#define CORE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/event.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Event types
#define READ_EVENT 1
#define WRITE_EVENT 2

// Event structure
typedef struct Event {
    int fd;
    int events;
    void (*callback)(int, void *);
    void *arg;
} Event;

// Connection structure
typedef struct Connection {
    int fd;
    char *buffer;
    int buffer_size;
    int buffer_pos;
    int state;
} Connection;

// Network handler structure
typedef struct NetworkHandler {
    void (*handle_request)(Connection *conn);
} NetworkHandler;

// Event loop structure
typedef struct EventLoop {
    int epoll_fd;
    int kqueue_fd;
    Event *events;
    int max_events;
    pthread_t thread_id;
} EventLoop;

// Connection pool structure
typedef struct ConnectionPool {
    Connection *connections;
    int size;
    int next_index;
} ConnectionPool;

// Function declarations
EventLoop *event_loop_create(int max_events);
void event_loop_add_event(EventLoop *loop, int fd, int events, void (*callback)(int, void *), void *arg);
void event_loop_del_event(EventLoop *loop, int fd);
void event_loop_mod_event(EventLoop *loop, int fd, int events);
void event_loop_dispatch(EventLoop *loop);
ConnectionPool *connection_pool_create(int size);
Connection *connection_pool_get(ConnectionPool *pool);
void connection_pool_release(ConnectionPool *pool, Connection *conn);
NetworkHandler *network_handler_create(void (*handle_request)(Connection *conn));

#endif // CORE_H