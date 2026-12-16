#!/usr/bin/env bash
# Builds the Git repository used in Part 6.
#
# Usage: setup-audit-repo.sh BOOK_DIR TARGET_DIR
#   BOOK_DIR    the unpacked book files (the folder with exercises/ and projects/)
#   TARGET_DIR  a new folder for the repository; it must not exist
#
# Result: branch main holds Snipbox v2 and is pushed to a local bare
# repository TARGET_DIR.origin.git (remote "origin"); branch weekend holds
# the weekend changes in one commit, including the committed .env file.
set -euo pipefail

[ $# -eq 2 ] || { echo "usage: $0 BOOK_DIR TARGET_DIR" >&2; exit 2; }
book=$(cd "$1" && pwd)
target=$2
[ ! -e "$target" ] || { echo "already exists: $target" >&2; exit 1; }
[ -d "$book/projects/04-snipbox-v2/finished" ] || { echo "not the book folder: $book" >&2; exit 1; }

mkdir "$target"
target=$(cd "$target" && pwd)
git init -q --bare -b main "$target.origin.git"
cd "$target"
git init -q -b main
cp -r "$book/projects/04-snipbox-v2/finished/." .
printf 'snipbox\n*.db\n*.db-*\n' > .gitignore
git add .
git commit -q -m "Snipbox v2: accounts, private snippets, pagination"
git remote add origin "$target.origin.git"
git push -q -u origin main

git switch -q -c weekend
git rm -q -r --cached . > /dev/null
find . -path ./.git -prune -o -type f ! -name .gitignore -exec rm {} +
cp -r "$book/projects/05-snipbox-audit/starter/." .
mv dot-env .env
git add -A
git commit -q -m "Weekend: search highlight, sort, export, debug page, notifications, view counter"
git log --oneline --all
