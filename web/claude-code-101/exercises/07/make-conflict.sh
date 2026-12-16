#!/usr/bin/env bash
# Chapter 7: builds a practice repository with two branches that
# change the same line, so that merging them gives a conflict.
#
# Usage: bash make-conflict.sh <new-folder>
# The folder must not exist yet. Nothing outside it is changed.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: bash make-conflict.sh <new-folder>" >&2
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
# Identity for this practice repository only.
git config user.name "Practice"
git config user.email "practice@example.com"

cat > greeting.go <<'GO'
package main

import "fmt"

func main() {
	fmt.Println("Hello from snipbox")
}
GO
git add greeting.go
git commit -q -m "Add greeting"

git switch -q -c friendly
sed -i.bak 's/Hello from snipbox/Hi there, welcome to snipbox/' greeting.go && rm -f greeting.go.bak
git commit -q -am "Make the greeting friendlier"

git switch -q main
sed -i.bak 's/Hello from snipbox/Snipbox is running/' greeting.go && rm -f greeting.go.bak
git commit -q -am "Say that the server is running"

echo "Practice repository ready in $dir"
echo "Branches: main and friendly. Both changed the same line of greeting.go."
echo "Next: cd $dir && git merge friendly"
