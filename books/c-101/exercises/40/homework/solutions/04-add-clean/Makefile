# Homework 40, problem 4 -- solution.
# clean has no prerequisites, so as long as no file named clean exists,
# make always runs its recipe. Once one exists, make sees a target that
# is up to date and does nothing: "make: 'clean' is up to date.".
# .PHONY tells make that all and clean are names of jobs, not files, so
# it runs them whatever files exist.
# Run make in this folder: cd exercises/40/homework/solutions/04-add-clean && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

.PHONY: all clean

all: stack

stack: main.o stack.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: stack.h
stack.o: stack.h

clean:
	rm -f stack *.o
