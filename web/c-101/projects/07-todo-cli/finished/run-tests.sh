#!/bin/bash
# To-do Tool -- end-to-end tests for ./todo, in the style of Chapter 39.
# Each tests/NAME-input.txt holds todo commands, one per line, without
# the program name. For each test the task file test-todo.txt starts
# empty, or as a copy of tests/NAME-data.txt when there is one. Every
# command runs as ./todo -f test-todo.txt COMMAND; its output, messages
# and exit status are collected, followed by the task file as it is at
# the end, and compared with tests/NAME-expected.txt. make test runs it
# after building ./todo:
#   cd projects/07-todo-cli/finished && make test

tests="$(dirname "$0")/tests"
data=test-todo.txt
failed=0

for input in "$tests"/*-input.txt; do
    name=$(basename "$input" -input.txt)
    rm -f "$data"
    if [ -f "$tests/$name-data.txt" ]; then
        cp "$tests/$name-data.txt" "$data"
    fi

    while IFS= read -r command; do
        echo "\$ todo $command"
        eval "./todo -f $data $command" 2>&1
        echo "exit status $?"
    done < "$input" > actual.txt
    if [ -f "$data" ]; then
        echo "--- $data" >> actual.txt
        cat "$data" >> actual.txt
    fi

    if diff "$tests/$name-expected.txt" actual.txt; then
        echo "pass: $name"
    else
        echo "FAIL: $name"
        failed=$((failed + 1))
    fi
done
rm -f actual.txt "$data"

if [ "$failed" -gt 0 ]; then
    echo "$failed test(s) failed."
    exit 1
fi
echo "All tests passed."
