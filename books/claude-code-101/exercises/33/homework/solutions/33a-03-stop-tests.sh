#!/usr/bin/env bash
# Page 33a, Problem 3, fixed. Stop hook: when Go files have changed, run
# the tests before Claude may finish its turn. Needs jq and git.
set -euo pipefail

input="$(cat)"

# Claude is already continuing because of this hook: let it stop,
# so a test that cannot be fixed does not keep the turn going.
if [ "$(jq -r '.stop_hook_active // false' <<<"$input")" = "true" ]; then
	exit 0
fi

cd "${CLAUDE_PROJECT_DIR:-.}"

# Nothing to test when no Go file differs from the last commit.
if [ -z "$(git status --porcelain -- '*.go' 'go.mod' 'go.sum')" ]; then
	exit 0
fi

if out="$(go test ./... 2>&1)"; then
	exit 0
fi

jq -n --arg out "$(tail -n 30 <<<"$out")" '{
  decision: "block",
  reason: ("go test ./... fails. Fix the cause before finishing:\n" + $out)
}'
exit 0
