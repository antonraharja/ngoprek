#!/usr/bin/env bash
# snapshot-pages.sh: save the status and body of a fixed list of Snipbox
# pages into a directory, one file per page, so that two builds can be
# compared with diff -r.
#
#   ./snapshot-pages.sh http://localhost:4000 out-before
set -euo pipefail

if [ $# -ne 2 ]; then
	echo "usage: $0 BASE_URL OUT_DIR" >&2
	exit 2
fi
base="$1"
out="$2"
mkdir -p "$out"

for path in / "/?q=hello" /snippets/1 /snippets/1/raw /snippets/abc /snippets/99 /healthz; do
	name=$(printf '%s' "$path" | tr -c 'a-z0-9' '_')
	curl -s -w '\nstatus %{http_code}\n' "$base$path" > "$out/$name"
done
echo "saved $(ls "$out" | wc -l) pages in $out"
