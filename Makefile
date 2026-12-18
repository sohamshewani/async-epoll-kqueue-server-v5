CC := gcc
CFLAGS := -Wall -g
SRCS := $(wildcard src/*.c)
OBJS := $(SRCS:.c=.o)
EXEC := async-epoll-kqueue-server

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lpthread

test: all
	./$(EXEC) --test

clean:
	rm -f $(EXEC) $(OBJS) tests/test_runner.log