#!/bin/bash
# Chapter 02b: a short report about a call log.
# Use: bash 02b-report.sh FILE

if [ ! -r "$1" ]; then
	echo "Use: bash $0 FILE" >&2
	exit 1
fi

echo "Calls in the file:"
wc -l < "$1"

echo "Results:"
cut -d';' -f4 "$1" | sort | uniq -c | sort -rn

echo "Calls per hour:"
cut -c12-13 "$1" | sort | uniq -c

echo "Seconds of talking per caller:"
awk -F';' '{ s[$2] += $5 } END { for (p in s) print p, s[p] }' "$1" | sort
