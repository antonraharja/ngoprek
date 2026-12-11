#!/bin/bash
# Homework 39, problem 4: End-to-end tests for grades.
#
# This is run-tests.sh from Chapter 39, running ./grades. tests/ has one
# case, basic. Add a case for each of these, as NAME-input.txt and
# NAME-expected.txt, writing the expected file by hand from the rules,
# not by copying what the program prints:
#   - empty input,
#   - every boundary between two grades: 100, 90, 89, 80, 79, 70, 69,
#     60, 59 and 0,
#   - bad lines: a word, 101, -1, 7.5 and an empty line,
#   - good and bad lines mixed. When the output goes to a file, stderr
#     is written at once and stdout only when the program ends
#     (Chapter 36), so the error lines come first in the expected file.
# Run from ~/c-work, after compiling ./grades:
#   bash exercises/39/homework/04-grades-tests/run-tests.sh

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
