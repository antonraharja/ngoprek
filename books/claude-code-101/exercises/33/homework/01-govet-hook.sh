#!/usr/bin/env bash
# PostToolUse hook: run go vet on the package of a .go file that Claude
# has just written or edited. Reads the hook JSON on stdin. Needs jq.
#
# Finish this script: when go vet reports a problem, Claude must see the
# report. When the file is not a .go file, do nothing.
set -euo pipefail

file="$(jq -r '.tool_input.file_path // empty')"

# TODO
