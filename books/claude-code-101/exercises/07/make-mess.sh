#!/usr/bin/env bash
# Chapter 7 homework: builds a practice repository in a messy state:
# a bad commit on top of good ones, an unstaged edit, and an untracked
# file. The homework asks you to clean it up with the commands from
# the chapter.
#
# Usage: bash make-mess.sh <new-folder>
# The folder must not exist yet. Nothing outside it is changed.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: bash make-mess.sh <new-folder>" >&2
	exit 2
fi
dir="$1"
if [ -e "$dir" ]; then
	echo "error: $dir already exists" >&2
	exit 1
fi

mkdir -p "$dir"
cd "$dir"
git init -q -b main
git config user.name "Practice"
git config user.email "practice@example.com"

cat > limits.go <<'GO'
package main

const (
	maxTitle = 100
	maxBody  = 20000
)
GO
git add limits.go
git commit -q -m "Add size limits"

cat > notes.txt <<'TXT'
Snipbox notes
- titles are short
TXT
git add notes.txt
git commit -q -m "Add notes"

# The bad commit: the body limit drops to 20.
sed -i.bak 's/maxBody  = 20000/maxBody  = 20/' limits.go && rm -f limits.go.bak
git commit -q -am "Tidy limits"

# An unstaged edit you do not want.
echo "- DO NOT KEEP THIS LINE" >> notes.txt

# An untracked file you do want to keep for later.
echo "idea: search by owner" > ideas.txt

echo "Practice repository ready in $dir"
