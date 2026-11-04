#!/bin/bash
# Build books in books/ into web/<book>/, then copy site/ into web/.
# Usage: ./rebuild.sh [--pdf] [book ...]
#   no book names: every directory in books/ that has book.json
#   --pdf: also regenerate print.html and the PDFs

set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
BOOKS_DIR="$ROOT/books"
WEB_DIR="$ROOT/web"

pdf_flag=()
books=()
for arg in "$@"; do
	case "$arg" in
		--pdf) pdf_flag=(--pdf) ;;
		-*) echo "unknown option: $arg" >&2; exit 1 ;;
		*) books+=("$arg") ;;
	esac
done

all_books=()
for d in "$BOOKS_DIR"/*/; do
	[ -f "$d/book.json" ] && all_books+=("$(basename "$d")")
done

if [ ${#all_books[@]} -eq 0 ]; then
	echo "no books found in $BOOKS_DIR" >&2
	exit 1
fi

if [ ${#books[@]} -eq 0 ]; then
	books=("${all_books[@]}")
fi

for b in "${books[@]}"; do
	if [[ ! "$b" =~ ^[a-z0-9][a-z0-9-]*$ ]]; then
		echo "invalid book name: $b" >&2
		exit 1
	fi
	if [ ! -f "$BOOKS_DIR/$b/book.json" ]; then
		echo "not a book (no book.json): $BOOKS_DIR/$b" >&2
		exit 1
	fi
done

for b in "${books[@]}"; do
	echo "[$b] build"
	python3 "$ROOT/engine/build.py" "$b" ${pdf_flag[@]+"${pdf_flag[@]}"}
done

# Book directories are excluded so --delete only affects site files and
# directories of books that no longer exist.
excludes=(--exclude=/book.htaccess --exclude=/site.json --exclude=/landing.html --exclude=/index.html)
for b in "${all_books[@]}"; do
	excludes+=("--exclude=/$b/")
done
echo "[site] copy site/ -> web/"
rsync -a --delete "${excludes[@]}" "$ROOT/site/" "$WEB_DIR/"
python3 "$ROOT/engine/build_landing.py"
