CC = gcc
CFLAGS = -Wall -fPIC
LDFLAGS = -ldl

all: main

queue.so: queue.c queue.h
	$(CC) $(CFLAGS) -shared -o $@ $<

stack.so: stack.c stack.h
	$(CC) $(CFLAGS) -shared -o $@ $<

main: main.c queue.so stack.so
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	rm -f main *.so
