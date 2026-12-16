#!/usr/bin/env bash
# Builds a small practice repository with a release history, for
# Chapter 31. Usage: make-practice-repo.sh DIRECTORY
# DIRECTORY must not exist yet. Nothing is pushed anywhere.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: make-practice-repo.sh DIRECTORY" >&2
	exit 2
fi
dir="$1"
if [ -e "$dir" ]; then
	echo "make-practice-repo.sh: $dir already exists" >&2
	exit 1
fi

mkdir -p "$dir"
cd "$dir"
git init -q -b main
export GIT_AUTHOR_NAME=Ana GIT_AUTHOR_EMAIL=ana@example.com
export GIT_COMMITTER_NAME=Ana GIT_COMMITTER_EMAIL=ana@example.com

commit() { # commit DATE MESSAGE
	GIT_AUTHOR_DATE="$1" GIT_COMMITTER_DATE="$1" git commit -q -m "$2"
}

echo "1.0.0" >VERSION
printf '# Changelog\n\n## [Unreleased]\n\n## [1.0.0] - 2026-12-16\n\nFirst release.\n' >changelog.md
printf 'package main\n\nfunc main() {}\n' >main.go
git add .
commit "2026-12-16T09:00:00Z" "Release 1.0.0"
GIT_COMMITTER_DATE="2026-12-16T09:00:00Z" git tag -a v1.0.0 -m "Snipbox 1.0.0"

echo "// trusted proxies" >>main.go
git add main.go
commit "2026-12-17T10:00:00Z" "Add -trusted-proxy flag; use X-Forwarded-For only from trusted proxies"

echo "/* footer */" >style.css
git add style.css
commit "2026-12-17T11:00:00Z" "Fix footer overlapping the pager on small screens"

echo "// typo" >>main.go
git add main.go
commit "2026-12-18T08:00:00Z" "Fix typo in a comment"

echo "// count" >>main.go
git add main.go
commit "2026-12-18T09:30:00Z" "Show the number of search results above the list"

echo "// deps" >>main.go
git add main.go
commit "2026-12-19T07:00:00Z" "Update modernc.org/sqlite to v1.64.1"

echo "practice repository ready in $dir"
