CC ?= gcc
CFLAGS ?= -O3 -std=c99 -Wall -Wextra -Werror

.PHONY: test bench clean

test: test_all
	./test_all

bench: bench_all
	./bench_all

test_all: test_all.c *.h
	$(CC) $(CFLAGS) test_all.c -lm -o test_all

bench_all: bench_all.c *.h
	$(CC) $(CFLAGS) bench_all.c -o bench_all

clean:
	rm -f test_all bench_all
