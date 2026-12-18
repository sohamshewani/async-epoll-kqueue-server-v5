#ifndef EVENT_LOOP_H
#define EVENT_LOOP_H

#include "core.h"

EventLoop *event_loop_create(int max_events);
void event_loop_add_event(EventLoop *loop, int fd, int events, void (*callback)(int, void *), void *arg);
void event_loop_del_event(EventLoop *loop, int fd);
void event_loop_mod_event(EventLoop *loop, int fd, int events);
void event_loop_dispatch(EventLoop *loop);

#endif // EVENT_LOOP_H