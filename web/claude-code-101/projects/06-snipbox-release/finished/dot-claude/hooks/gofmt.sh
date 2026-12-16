#!/usr/bin/env bash
# PostToolUse hook: run gofmt on a .go file that Claude has just written
# or edited. Reads the hook JSON on stdin. Needs jq.
set -euo pipefail

file="$(jq -r '.tool_input.file_path // empty')"
case "$file" in
*.go) ;;
*) exit 0 ;;
esac
[ -f "$file" ] || exit 0

if ! out="$(gofmt -l -w "$file" 2>&1)"; then
	# Exit code 2: the message on stderr goes back to Claude.
	echo "gofmt failed on $file: $out" >&2
	exit 2
fi
exit 0
