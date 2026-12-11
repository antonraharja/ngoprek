#!/bin/bash
# Chapter 40 example: the end-to-end tests for ./sum from Chapter 39,
# unchanged. For every tests/NAME-input.txt it runs ./sum with that file
# as input, and compares everything the program printed, plus its exit
# status, with tests/NAME-expected.txt. make test runs it after
# building ./sum:
#   cd exercises/40/03-tests && make test

tests="$(dirname "$0")/tests"
failed=0

for input in "$tests"/*-input.txt; do
    name=$(basename "$input" -input.txt)
    { ./sum < "$input" 2>&1; echo "exit status $?"; } > actual.txt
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
