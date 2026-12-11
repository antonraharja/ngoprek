#!/bin/bash
# Homework 39, problem 4 -- solution: run-tests.sh, unchanged.
# Run from ~/c-work, after compiling ./grades:
#   bash exercises/39/homework/solutions/04-grades-tests/run-tests.sh

tests="$(dirname "$0")/tests"
failed=0

for input in "$tests"/*-input.txt; do
    name=$(basename "$input" -input.txt)
    { ./grades < "$input" 2>&1; echo "exit status $?"; } > actual.txt
    if diff "$tests/$name-expected.txt" actual.txt; then
        echo "pass: $name"
    else
        echo "FAIL: $name"
        failed=$((failed + 1))
    fi
done
rm -f actual.txt

if [ "$failed" -gt 0 ]; then
    echo "$failed test(s) failed."
    exit 1
fi
echo "All tests passed."
