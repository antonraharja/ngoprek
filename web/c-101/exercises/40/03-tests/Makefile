# Chapter 40 example: builds sum and its tests. make builds sum, make
# test builds test-parse and runs it and run-tests.sh, make clean
# removes everything make made. gcc finds the header dependencies
# (-MMD -MP). Everything is built with AddressSanitizer; after make
# clean, make SANITIZE= builds without it.
# Run make in this folder: cd exercises/40/03-tests && make

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)
LDLIBS =

.PHONY: all test clean

all: sum

sum: main.o parse.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

test-parse: test_parse.o parse.o check.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: sum test-parse
	./test-parse
	bash run-tests.sh

clean:
	rm -f sum test-parse *.o *.d

# The .d files that gcc writes with -MMD. The - in front tells make to
# go on when they do not exist yet.
-include main.d parse.d check.d test_parse.d
