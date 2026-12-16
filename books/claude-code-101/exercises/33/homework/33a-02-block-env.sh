#!/usr/bin/env bash
# Page 33a, Problem 2. The .env hook of Chapter 33, which answers with
# exit code 2. Rewrite it to answer with a JSON permission decision.
set -euo pipefail

input="$(cat)"
file="$(jq -r '.tool_input.file_path // empty' <<<"$input")"
name="$(basename -- "$file")"

case "$name" in
.env | .env.* | dot-env) ;;
*) exit 0 ;;
esac

log="${CLAUDE_PROJECT_DIR:-.}/.claude/security-events.log"
jq -cn --arg time "$(date -u +%Y-%m-%dT%H:%M:%SZ)" \
	--arg event "env_read_blocked" \
	--arg file "$file" \
	--arg session "$(jq -r '.session_id // empty' <<<"$input")" \
	'{time: $time, event: $event, file: $file, session: $session}' >>"$log"

# Exit code 2 blocks the tool call; stderr tells Claude why.
echo "Reading $name is not allowed in this project. Ask the user for the value you need." >&2
exit 2
