CC = gcc
CFLAGS = -I../../runtime/include -g -Wall
RUNTIME_SRCS = ../../runtime/src/io.c ../../runtime/src/value.c ../../runtime/src/data.c ../../runtime/src/stdlib.c ../../runtime/src/cleanup.c

all: test_runtime

test_runtime: test_runtime.c $(RUNTIME_SRCS)
	$(CC) $(CFLAGS) -o test_runtime test_runtime.c $(RUNTIME_SRCS)

run: test_runtime
	./test_runtime

clean:
	rm -f test_runtime

.PHONY: all run clean

