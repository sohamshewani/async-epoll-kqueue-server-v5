#include "core.h"
#include <stdbool.h>

EventLoop *event_loop_create(int max_events) {
    EventLoop *loop = (EventLoop *)malloc(sizeof(EventLoop));
    loop->epoll_fd = epoll_create1(0);
    loop->kqueue_fd = kqueue();
    loop->events = (Event *)calloc(max_events, sizeof(Event));
    loop->max_events = max_events;
    pthread_create(&loop->thread_id, NULL, event_loop_thread, loop);
    return loop;
}

void event_loop_add_event(EventLoop *loop, int fd, int events, void (*callback)(int, void *), void *arg) {
    Event event = {fd, events, callback, arg};
    epoll_event epoll_event;
    epoll_event.events = events;
    epoll_event.data.fd = fd;
    if (epoll_ctl(loop->epoll_fd, EPOLL_CTL_ADD, fd, &epoll_event) == -1) {
        perror("epoll_ctl error");
        exit(EXIT_FAILURE);
    }
}

void event_loop_del_event(EventLoop *loop, int fd) {
    epoll_event epoll_event;
    epoll_event.events = 0;
    epoll_event.data.fd = fd;
    if (epoll_ctl(loop->epoll_fd, EPOLL_CTL_DEL, fd, &epoll_event) == -1) {
        perror("epoll_ctl error");
        exit(EXIT_FAILURE);
    }
}

void event_loop_mod_event(EventLoop *loop, int fd, int events) {
    epoll_event epoll_event;
    epoll_event.events = events;
    epoll_event.data.fd = fd;
    if (epoll_ctl(loop->epoll_fd, EPOLL_CTL_MOD, fd, &epoll_event) == -1) {
        perror("epoll_ctl error");
        exit(EXIT_FAILURE);
    }
}

void event_loop_dispatch(EventLoop *loop) {
    int nfds;
    epoll_event *events;
    while (1) {
        nfds = epoll_wait(loop->epoll_fd, events, loop->max_events, -1);
        if (nfds == -1) {
            perror("epoll_wait error");
            exit(EXIT_FAILURE);
        }
        for (int i = 0; i < nfds; i++) {
            Event *event = &loop->events[i];
            if (event->events & events[i].events) {
                if (event->callback != NULL) {
                    event->callback(events[i].data.fd, event->arg);
                }
            }
        }
    }
}

void event_loop_thread(void *arg) {
    EventLoop *loop = (EventLoop *)arg;
    event_loop_dispatch(loop);
}

