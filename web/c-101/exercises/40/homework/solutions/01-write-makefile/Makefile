# Homework 40, problem 1 -- solution.
# geometry.c uses sqrt, so LDLIBS is -lm. It goes at the end of the
# link command, after the object files that need it. Both object files
# include geometry.h, so both depend on it.
# Run make in this folder: cd exercises/40/homework/solutions/01-write-makefile && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic
LDLIBS = -lm

.PHONY: all clean

all: distance

distance: main.o geometry.o
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: geometry.h
geometry.o: geometry.h

clean:
	rm -f distance *.o
