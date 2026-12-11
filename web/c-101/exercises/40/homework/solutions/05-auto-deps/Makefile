# Homework 40, problem 5 -- solution.
# -MMD makes gcc write a .d file next to each object file, listing the
# headers it included; -MP adds an empty rule for each header, so that a
# deleted header does not stop make. -include reads the .d files, and
# the - lets the first make run before they exist. No header is listed
# by hand.
# Run make in this folder: cd exercises/40/homework/solutions/05-auto-deps && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP

.PHONY: all clean

all: rpn

rpn: main.o rpn.o stack.o parse.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f rpn *.o *.d

-include main.d rpn.d stack.d parse.d
