#!/usr/bin/env bash
# PreToolUse hook for the Read tool: refuse to read .env files with a JSON
# permission decision, and log every refusal. Needs jq.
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

# JSON is read only when the exit code is 0.
jq -n --arg name "$name" '{
  hookSpecificOutput: {
    hookEventName: "PreToolUse",
    permissionDecision: "deny",
    permissionDecisionReason: ("Reading " + $name + " is not allowed in this project. Ask the user for the value you need.")
  },
  systemMessage: ("Blocked a read of " + $name + ".")
}'
exit 0
