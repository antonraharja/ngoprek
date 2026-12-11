# Homework 40, problem 2 -- solution.
# Bug 1: the recipe of the pattern rule started with four spaces, so
# make stopped with "missing separator". A recipe line starts with a
# tab.
# Bug 2: main.c includes bar.h and uses BAR_WIDTH, but only bar.o was
# listed as depending on bar.h. After a change to bar.h, make compiled
# bar.c again and linked the old main.o, so the rulers kept the old
# width. main.o: bar.h fixes it.
# Run make in this folder: cd exercises/40/homework/solutions/02-fix-makefile && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

.PHONY: all clean

all: chart

chart: main.o bar.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: bar.h
bar.o: bar.h

clean:
	rm -f chart *.o
