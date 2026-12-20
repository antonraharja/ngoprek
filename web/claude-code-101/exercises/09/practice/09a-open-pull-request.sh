#!/usr/bin/env bash
# Chapter 09a: builds a practice remote and a clone in the middle of a
# pull request: the branch limit-name has two pushed commits, and main
# has moved on since the branch was made.
#
# Usage: bash 09a-open-pull-request.sh <new-folder>
# Creates <new-folder>/remote.git and <new-folder>/snipbox. The folder
# must not exist yet. Nothing outside it is changed, and nothing uses
# the network.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: bash 09a-open-pull-request.sh <new-folder>" >&2
	exit 2
fi
dir="$1"
if [ -e "$dir" ]; then
	echo "error: $dir already exists" >&2
	exit 1
fi

# Fixed names and dates, so your commit hashes are the ones in the book.
minute=0
commit() { # commit <name> <message>
	minute=$((minute + 10))
	when="$(printf '2026-12-01T%02d:%02d:00+0700' $((9 + minute / 60)) $((minute % 60)))"
	GIT_AUTHOR_NAME="$1" GIT_AUTHOR_EMAIL="$1@example.com" GIT_AUTHOR_DATE="$when" \
	GIT_COMMITTER_NAME="$1" GIT_COMMITTER_EMAIL="$1@example.com" GIT_COMMITTER_DATE="$when" \
		git -c commit.gpgsign=false commit -q -m "$2"
}
identity() { # for the commits you make yourself in this practice repository
	git config user.name "$1"
	git config user.email "$1@example.com"
}

mkdir -p "$dir"
cd "$dir"
git init -q --bare -b main remote.git
git init -q -b main snipbox
cd snipbox
identity ana
git remote add origin ../remote.git

printf 'package main\n\nconst maxTitle = 100\n' > limits.go
printf '# Snipbox\n' > readme.md
git add -A
commit ana "Start Snipbox"
git push -q -u origin main

git switch -q -c limit-name
printf 'package main\n\nfunc nameOK(s string) bool {\n\treturn len(s) < 32\n}\n' > name.go
git add -A
commit ana "Limit the name to 32 characters"
printf '\nNames have at most 32 characters.\n' >> readme.md
git add -A
commit ana "Describe the name limit"
git push -q -u origin limit-name

git switch -q main
printf 'package main\n\nconst maxTitle = 120\n' > limits.go
git add -A
commit budi "Allow longer titles"
git push -q origin main
git switch -q limit-name

echo "Practice repository ready in $dir/snipbox, on branch limit-name"
