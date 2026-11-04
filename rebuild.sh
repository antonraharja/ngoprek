#!/bin/bash
# Build books in ../books/ and copy each book/ output into web/<book>/.
# Usage: ./rebuild.sh [--pdf] [book ...]
#   no book names: every directory in ../books/ that has build.py
#   --pdf: pass --pdf to build.py (also regenerates the PDFs)

set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
BOOKS_DIR="$ROOT/../books"
WEB_DIR="$ROOT/web"

pdf_flag=""
books=()
for arg in "$@"; do
	case "$arg" in
		--pdf) pdf_flag="--pdf" ;;
		-*) echo "unknown option: $arg" >&2; exit 1 ;;
		*) books+=("$arg") ;;
	esac
done

if [ ${#books[@]} -eq 0 ]; then
	for d in "$BOOKS_DIR"/*/; do
		[ -f "$d/build.py" ] && books+=("$(basename "$d")")
	done
fi

if [ ${#books[@]} -eq 0 ]; then
	echo "no books found in $BOOKS_DIR" >&2
	exit 1
fi

for b in "${books[@]}"; do
	if [[ ! "$b" =~ ^[a-z0-9][a-z0-9-]*$ ]]; then
		echo "invalid book name: $b" >&2
		exit 1
	fi
	if [ ! -f "$BOOKS_DIR/$b/build.py" ]; then
		echo "not a book (no build.py): $BOOKS_DIR/$b" >&2
		exit 1
	fi
done

for b in "${books[@]}"; do
	echo "[$b] build"
	(cd "$BOOKS_DIR/$b" && python3 build.py $pdf_flag)
	echo "[$b] copy book/ -> web/$b/"
	mkdir -p "$WEB_DIR/$b"
	rsync -a --delete "$BOOKS_DIR/$b/book/" "$WEB_DIR/$b/"
done
