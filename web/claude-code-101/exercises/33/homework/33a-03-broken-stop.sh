#!/usr/bin/env bash
# Page 33a, Problem 3. A Stop hook that should keep Claude working until
# the tests pass. It has four problems. Find and fix them.
set -euo pipefail

if ! out="$(go test ./... 2>&1)"; then
	jq -n --arg out "$out" '{decision: "block", reason: ("Tests fail:\n" + $out)}'
	exit 2
fi
exit 0
