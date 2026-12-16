CC = gcc
CFLAGS = -Wall -Wextra -D_POSIX_C_SOURCE=200809L

.PHONY: all clean

all: enseash hello signal_test

enseash: enseash.c
	$(CC) $(CFLAGS) $< -o $@

hello: hello.c
	$(CC) $(CFLAGS) $< -o $@

signal_test: signal_test.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f enseash hello signal_test
