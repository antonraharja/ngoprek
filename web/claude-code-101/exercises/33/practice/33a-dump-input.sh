#!/usr/bin/env bash
# Debugging hook: append the JSON that Claude Code sends to a log file,
# then do nothing else. Attach it to any event to see its input.
set -euo pipefail

log="${CLAUDE_PROJECT_DIR:-.}/.claude/hook-input.log"
cat >>"$log"
echo >>"$log"
exit 0
