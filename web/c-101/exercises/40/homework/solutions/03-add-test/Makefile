# Homework 40, problem 3 -- solution.
# test-text gets a link rule like trim, from its own object files. test
# depends on test-text, so make builds it first, and runs it as the
# recipe. When a check fails, test-text exits with status 1, and make
# stops with "Error 1". test is a name, not a file, so it is .PHONY.
# Run make in this folder: cd exercises/40/homework/solutions/03-add-test && make test

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)

.PHONY: all test clean

all: trim

trim: main.o text.o
	$(CC) $(SANITIZE) -o $@ $^

test-text: test_text.o text.o check.o
	$(CC) $(SANITIZE) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: test-text
	./test-text

clean:
	rm -f trim test-text *.o *.d

-include main.d text.d test_text.d check.d
