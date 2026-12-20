#!/usr/bin/env bash
# Chapter 08a: builds a practice remote and two clones of it, as if Ana
# and Budi work on the same repository. Budi has pushed a commit to main
# and a branch. Ana has a commit on the same line that is not pushed,
# and has not fetched yet.
#
# Usage: bash 08a-two-clones.sh <new-folder>
# Creates <new-folder>/remote.git, <new-folder>/ana and
# <new-folder>/budi. The folder must not exist yet. Nothing outside it
# is changed, and nothing uses the network.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: bash 08a-two-clones.sh <new-folder>" >&2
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

git init -q -b main ana
cd ana
identity ana
git remote add origin ../remote.git
printf '# Snipbox\n\nStatus: planned\n' > readme.md
git add -A
commit ana "Add readme"
git push -q -u origin main
cd ..

git clone -q remote.git budi
cd budi
identity budi
git remote set-url origin ../remote.git
sed -i.bak 's/Status: planned/Status: in development/' readme.md && rm -f readme.md.bak
git add -A
commit budi "Update the status"
git push -q origin main
git switch -q -c search
echo "Search: by title and body" >> readme.md
git add -A
commit budi "Describe the search"
git push -q -u origin search
git switch -q main
cd ..

cd ana
sed -i.bak 's/Status: planned/Status: version 1 in progress/' readme.md && rm -f readme.md.bak
git add -A
commit ana "Say which version is in progress"

echo "Practice remote and clones ready in $dir: remote.git, ana, budi"
