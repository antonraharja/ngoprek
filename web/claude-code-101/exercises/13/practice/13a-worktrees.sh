#!/usr/bin/env bash
# Chapter 13a: builds a practice repository with a main folder and two
# worktrees, each on its own branch, so you can practise starting one
# session per worktree, committing, merging back and removing them.
#
# Usage: bash 13a-worktrees.sh <new-folder>
# Creates <new-folder>/app (main), <new-folder>/app-title and
# <new-folder>/app-footer. The folder must not exist yet. Nothing
# outside it is changed.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: bash 13a-worktrees.sh <new-folder>" >&2
	exit 2
fi
dir="$1"
if [ -e "$dir" ]; then
	echo "error: $dir already exists" >&2
	exit 1
fi

mkdir -p "$dir/app"
cd "$dir/app"
git init -q -b main
# Identity for this practice repository only.
git config user.name "Practice"
git config user.email "practice@example.com"

cat > page.html <<'HTML'
<!DOCTYPE html>
<html lang="en">
<head><meta charset="utf-8"><title>Practice</title></head>
<body>
<h1>Snippets</h1>
<p>No snippets.</p>
<footer>Practice app</footer>
</body>
</html>
HTML
printf '*.db\n.env\n' > .gitignore
git add -A
git commit -q -m "Add the page"

# Ignored files stay in this folder; new worktrees do not get them.
echo "EXAMPLE_KEY=CHANGE-ME" > .env

git worktree add -q ../app-title -b title
git worktree add -q ../app-footer -b footer

echo "Done. Worktrees:"
git worktree list
