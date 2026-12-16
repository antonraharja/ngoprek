#!/usr/bin/env bash
# SessionStart hook: give Claude the branch, the last commits and the
# uncommitted files at the start of a session. Needs jq and git.
set -euo pipefail

cd "${CLAUDE_PROJECT_DIR:-.}"
git rev-parse --is-inside-work-tree >/dev/null 2>&1 || exit 0

branch="$(git branch --show-current)"
commits="$(git log --oneline -5)"
changes="$(git status --short)"

context="Branch: ${branch:-(detached HEAD)}
Last commits:
${commits}
Uncommitted files:
${changes:-(none)}"

jq -n --arg context "$context" '{
  hookSpecificOutput: {
    hookEventName: "SessionStart",
    additionalContext: $context
  }
}'
exit 0
