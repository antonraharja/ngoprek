#!/usr/bin/env bash
# Page 33a, Challenge. SessionStart hook: warn the user when a session
# starts on the main branch, and tell Claude to work on a branch.
set -euo pipefail

cd "${CLAUDE_PROJECT_DIR:-.}"
branch="$(git branch --show-current 2>/dev/null || true)"
[ "$branch" = "main" ] || exit 0

jq -n '{
  systemMessage: "This session started on main. Create a branch before changing files.",
  hookSpecificOutput: {
    hookEventName: "SessionStart",
    additionalContext: "The current branch is main. Do not commit to main. Before editing, propose a branch name and wait for the user."
  }
}'
exit 0
