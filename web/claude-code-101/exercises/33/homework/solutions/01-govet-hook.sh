#!/usr/bin/env bash
# PostToolUse hook: run go vet on the package of a .go file that Claude
# has just written or edited. Reads the hook JSON on stdin. Needs jq.
set -euo pipefail

file="$(jq -r '.tool_input.file_path // empty')"
case "$file" in
*.go) ;;
*) exit 0 ;;
esac
[ -f "$file" ] || exit 0

dir="$(dirname -- "$file")"
if ! out="$(cd "$dir" && go vet . 2>&1)"; then
	# Exit code 2: the report on stderr goes back to Claude.
	echo "go vet found problems after editing $file:" >&2
	echo "$out" >&2
	exit 2
fi
exit 0
