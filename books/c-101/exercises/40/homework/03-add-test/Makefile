# Homework 40, problem 3: Add a test target.
# This Makefile builds trim. Add a rule that builds test-text from
# test_text.o, text.o and check.o, and a target test that builds
# test-text and runs it. Add test to .PHONY, make clean remove test-text
# too, and add the new .d files to the -include line. Then break
# text_trim on purpose and check that make test fails.
# Run make in this folder: cd exercises/40/homework/03-add-test && make

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)

.PHONY: all clean

all: trim

trim: main.o text.o
	$(CC) $(SANITIZE) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f trim *.o *.d

-include main.d text.d
