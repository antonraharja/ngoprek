# Homework 40, problem 4: Add clean.
# This Makefile builds stack, but has no way to remove what it made.
# Add a target clean that removes stack and the object files, and run
# it. Then create a file named clean (touch clean) and run make clean
# again. Explain what make prints, and fix it with .PHONY, for all too.
# Run make in this folder: cd exercises/40/homework/04-add-clean && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

all: stack

stack: main.o stack.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: stack.h
stack.o: stack.h
