# Homework 40, problem 2: Fix the Makefile.
# This Makefile has two bugs. First run make and fix the error it
# reports. Then run ./chart, change BAR_WIDTH in bar.h from 20 to 30,
# run make and ./chart again, and look at the rulers. Find out why, fix
# the Makefile, and check that changing BAR_WIDTH back to 20 now
# rebuilds everything that uses it.
# Run make in this folder: cd exercises/40/homework/02-fix-makefile && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

.PHONY: all clean

all: chart

chart: main.o bar.o
	$(CC) -o $@ $^

%.o: %.c
    $(CC) $(CFLAGS) -c -o $@ $<

bar.o: bar.h

clean:
	rm -f chart *.o
