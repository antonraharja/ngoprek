#!/usr/bin/env bash
# PreToolUse hook for Edit and Write: while .claude/tests-frozen exists,
# refuse edits to *_test.go files, with a JSON answer. Needs jq.
set -euo pipefail

input="$(cat)"
file="$(jq -r '.tool_input.file_path // empty' <<<"$input")"

case "$file" in
*_test.go) ;;
*) exit 0 ;;
esac
[ -e "${CLAUDE_PROJECT_DIR:-.}/.claude/tests-frozen" ] || exit 0

jq -n --arg file "$file" '{
  hookSpecificOutput: {
    hookEventName: "PreToolUse",
    permissionDecision: "deny",
    permissionDecisionReason: ("Tests are frozen while a fix is in progress. Do not edit " + $file + "; change the code under test instead.")
  },
  systemMessage: ("Blocked an edit to " + $file + " (tests are frozen).")
}'
exit 0
