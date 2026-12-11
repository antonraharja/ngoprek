# Chapter 40 example: builds sum from main.c and parse.c. Each .c file
# is compiled to an object file of its own, so make compiles again only
# what changed. make clean removes everything make made.
# Run make in this folder: cd exercises/40/02-objects && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic
# Libraries for the link step: -lm when the program uses <math.h>.
# sum uses none.
LDLIBS =

.PHONY: all clean

all: sum

sum: main.o parse.o
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Which headers each object file depends on, written by hand.
main.o: parse.h
parse.o: parse.h

clean:
	rm -f sum *.o
