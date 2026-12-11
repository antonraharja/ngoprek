# To-do Tool -- the Makefile (finished). make builds todo, make test
# builds the two test programs and runs them and run-tests.sh, make
# clean removes everything make made. Everything is built with
# AddressSanitizer, as in Chapter 40; for a todo to keep and use, run
# make clean, then make SANITIZE=
# Run make in this folder: cd projects/07-todo-cli/finished && make

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)
LDLIBS =

.PHONY: all test clean

all: todo

todo: main.o task_list.o storage.o read_line.o parse.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

test-task-list: test_task_list.o task_list.o check.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

test-storage: test_storage.o storage.o read_line.o task_list.o check.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: todo test-task-list test-storage
	./test-task-list
	./test-storage
	bash run-tests.sh

clean:
	rm -f todo test-task-list test-storage *.o *.d

# The .d files that gcc writes with -MMD. The - in front tells make to
# go on when they do not exist yet.
-include main.d task_list.d storage.d read_line.d parse.d check.d test_task_list.d test_storage.d
