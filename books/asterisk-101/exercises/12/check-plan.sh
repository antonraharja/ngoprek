#!/usr/bin/env bash
# Chapter 12a: compare the dialplan with the plan, without making a call.
# Usage: sudo bash check-plan.sh plan.txt

set -eu

plan=$1
wrong=0

while read -r group number expected; do
    # Skip empty lines and comments.
    case "$group" in ""|"#"*) continue ;; esac

    # The first context in the answer is the one that will handle the call.
    # "< /dev/null" keeps asterisk from reading the rest of the plan.
    found=$(asterisk -rx "dialplan show $number@$group" < /dev/null \
        | grep -o "ontext '[^']*'" | head -n 1 | cut -d "'" -f 2) || true

    if [ "$found" = "$expected" ]; then
        echo "ok     $group $number $found"
    else
        echo "WRONG  $group $number: expected $expected, found ${found:-nothing}"
        wrong=$((wrong + 1))
    fi
done < "$plan"

echo "$wrong wrong"
[ "$wrong" -eq 0 ]
