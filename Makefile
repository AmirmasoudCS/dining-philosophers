CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -O2 -pthread
TARGET  = dining
SRCS    = main.c common.c naive.c ordered.c waiter.c
OBJS    = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c philosophers.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean