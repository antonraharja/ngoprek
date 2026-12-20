#!/usr/bin/env bash
# Chapter 06a: builds a practice repository with eight commits by two
# people. One of them broke the size limit; check.sh tells you whether
# the limit is right, but not when it went wrong.
#
# Usage: bash 06a-make-history.sh <new-folder>
# The folder must not exist yet. Nothing outside it is changed.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: bash 06a-make-history.sh <new-folder>" >&2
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
git init -q -b main
identity ana

cat > limits.go <<'GO'
package main

const (
	maxTitle = 100
	maxBody  = 20000
)
GO
cat > check.sh <<'SH'
#!/usr/bin/env bash
# Exit status 0 when the body limit is 20000, 1 when it is not.
grep -q 'maxBody *= 20000' limits.go
SH
git add -A
commit ana "Add size limits"

printf '# Snipbox\n\nSave and share text snippets.\n' > readme.md
git add -A
commit ana "Add readme"

printf 'package main\n\nfunc titleOK(s string) bool {\n\treturn len(s) <= maxTitle\n}\n' > title.go
git add -A
commit budi "Check the title length"

cat > limits.go <<'GO'
package main

// Limits for one snippet, in bytes.
const (
	maxTitle = 100
	maxBody  = 2000
	maxTags  = 5
)
GO
git add -A
commit budi "Add a tag limit"

printf '\nRun: go run . -addr localhost:4000 -db snipbox.db\n' >> readme.md
git add -A
commit ana "Say how to run it"

printf 'package main\n\nfunc bodyOK(s string) bool {\n\treturn len(s) <= maxBody\n}\n' > body.go
git add -A
commit ana "Check the body length"

git mv title.go validate.go
git add -A
commit budi "Rename title.go to validate.go"

printf '\nLicense: none yet.\n' >> readme.md
git add -A
commit ana "Add a license line"

echo "Practice repository ready in $dir"
git log --oneline
