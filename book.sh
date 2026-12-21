#!/bin/bash
# Manages books and the site. See "usage" below.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BOOKS_DIR="$ROOT/books"
WEB_DIR="$ROOT/web"
STRINGS="$ROOT/formats/strings.json"
SYNC_TARGET_FILE="$ROOT/.sync-target"

usage() {
	cat <<USAGE
Usage:
  ./book.sh add <book> --title TITLE --version VERSION --lang CODE SUBTITLE [--lang CODE SUBTITLE ...]
      Create a book with an empty first page per language, and build it.
  ./book.sh remove <book>
      Remove a book from books/, web/ and the landing page. Asks for confirmation.
  ./book.sh rebuild [--pdf DIR] [book ...]
      Build the named books, or all of them, then update site files in web/.
      --pdf also regenerates print.html, and writes the PDFs to DIR, outside web/.
  ./book.sh rebuild --site
      Only update site files and the landing page.
  ./book.sh sync [--dry-run]
      Make production match web/. Deletes remote files not present in web/.

add, remove and rebuild do not commit or deploy.
USAGE
}

die() {
	echo "error: $*" >&2
	exit 1
}

check_name() {
	[[ "$1" =~ ^[a-z0-9][a-z0-9-]*$ ]] ||
		die "invalid book name: $1 (use lowercase letters, digits and hyphens)"
}

list_books() {
	local d
	for d in "$BOOKS_DIR"/*/; do
		[ -f "$d/book.json" ] && basename "$d"
	done
	return 0
}

update_site() {
	local excludes=(--exclude=/book.htaccess --exclude=/site.json --exclude=/landing.html --exclude=/sitemap-page.html --exclude=/page.html --exclude=/library-page.html --exclude=/pages/ --exclude=/index.html)
	local b
	while IFS= read -r b; do
		excludes+=("--exclude=/$b/")
	done < <(list_books)
	echo "[site] copy site/ -> web/"
	rsync -a --delete "${excludes[@]}" "$ROOT/site/" "$WEB_DIR/"
	python3 "$ROOT/engine/build_landing.py"
}

cmd_rebuild() {
	local pdf_flag=() site_only="" books=() b
	while [ $# -gt 0 ]; do
		case "$1" in
			--pdf)
				[ $# -ge 2 ] || die "--pdf needs an output directory"
				pdf_flag=(--pdf "$2")
				shift 2
				;;
			--site) site_only=1; shift ;;
			-*) die "unknown option: $1" ;;
			*) books+=("$1"); shift ;;
		esac
	done

	[ -n "$(list_books)" ] || die "no books found in $BOOKS_DIR"

	if [ -n "$site_only" ]; then
		if [ ${#books[@]} -gt 0 ] || [ ${#pdf_flag[@]} -gt 0 ]; then
			die "--site takes no book names and no --pdf"
		fi
	elif [ ${#books[@]} -eq 0 ]; then
		while IFS= read -r b; do
			books+=("$b")
		done < <(list_books)
	fi

	for b in ${books[@]+"${books[@]}"}; do
		check_name "$b"
		[ -f "$BOOKS_DIR/$b/book.json" ] || die "not a book (no book.json): $BOOKS_DIR/$b"
	done

	for b in ${books[@]+"${books[@]}"}; do
		echo "[$b] build"
		python3 "$ROOT/engine/build.py" "$b" ${pdf_flag[@]+"${pdf_flag[@]}"}
	done

	update_site
}

cmd_add() {
	[ $# -ge 1 ] || { usage >&2; exit 1; }
	local name="$1" title="" version="" langs=()
	shift
	check_name "$name"
	while [ $# -gt 0 ]; do
		case "$1" in
			--title) [ $# -ge 2 ] || die "--title needs a value"; title="$2"; shift 2 ;;
			--version) [ $# -ge 2 ] || die "--version needs a value"; version="$2"; shift 2 ;;
			--lang) [ $# -ge 3 ] || die "--lang needs a code and a subtitle"; langs+=("$2" "$3"); shift 3 ;;
			*) die "unknown argument: $1" ;;
		esac
	done
	[ -n "$title" ] || die "--title is required"
	[ -n "$version" ] || die "--version is required"
	[ ${#langs[@]} -gt 0 ] || die "--lang is required"

	local book="$BOOKS_DIR/$name"
	[ ! -e "$book" ] || die "already exists: $book"

	# Validates the languages and prints book.json; nothing is created on failure.
	local config
	config="$(python3 - "$STRINGS" "$title" "${langs[@]}" <<'PY'
import json, sys
strings_path, title, *pairs = sys.argv[1:]
strings = json.load(open(strings_path, encoding="utf-8"))
codes, subtitles = pairs[::2], pairs[1::2]
if len(set(codes)) != len(codes):
    sys.exit("error: a language was given more than once")
missing = [c for c in codes if c not in strings]
if missing:
    sys.exit(f"error: add these languages to {strings_path} first: {', '.join(missing)}")
print(json.dumps({
    "title": title,
    "languages": codes,
    "lang_names": {c: strings[c]["language_name"] for c in codes},
    "subtitle": dict(zip(codes, subtitles)),
}, indent=2, ensure_ascii=False))
PY
	)"

	mkdir -p "$book"
	printf '%s\n' "$config" > "$book/book.json"
	printf '%s\n' "$version" > "$book/version"
	: > "$book/changelog.md"
	cat > "$book/license.md" <<-EOF
	# License

	Copyright $(date +%Y) Ngoprek.org contributors. See [\`CONTRIBUTORS.md\`](../../CONTRIBUTORS.md).

	- Book text: [Creative Commons Attribution 4.0 International (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/)
	- Code in \`exercises/\` and \`projects/\`: [Apache License 2.0](../../LICENSE)
	EOF
	local i code
	for ((i = 0; i < ${#langs[@]}; i += 2)); do
		code="${langs[i]}"
		mkdir "$book/$code"
		printf '[%s](index.md)\n' "$title" > "$book/$code/summary.md"
		printf '# %s\n' "$title" > "$book/$code/index.md"
	done

	cmd_rebuild "$name"
	echo "added $name: edit books/$name/<lang>/summary.md and add chapters, then run ./book.sh rebuild $name"
}

cmd_remove() {
	[ $# -eq 1 ] || { usage >&2; exit 1; }
	local name="$1"
	check_name "$name"
	local book="$BOOKS_DIR/$name"
	[ -f "$book/book.json" ] || die "not a book: $book"

	[ "$(list_books | grep -cvx -- "$name" || true)" -gt 0 ] ||
		die "this is the last book; the site needs at least one"
	[ -z "$(git -C "$ROOT" status --porcelain -- "$book")" ] ||
		die "$name has uncommitted changes; commit or discard them first"

	local typed=""
	read -r -p "Type the book name to remove $name: " typed || true
	[ "$typed" = "$name" ] || { echo; die "not removed: the name did not match"; }

	git -C "$ROOT" rm -rq -- "$book"
	rm -rf -- "$book"
	cmd_rebuild --site
	echo "removed $name: commit, then run ./book.sh sync to delete it from production"
}

cmd_sync() {
	local flags=(-avz)
	case "$#:${1:-}" in
		0:) ;;
		1:--dry-run) flags=(-avzn) ;;
		*) die "usage: ./book.sh sync [--dry-run]" ;;
	esac
	[ -f "$SYNC_TARGET_FILE" ] || die "missing $SYNC_TARGET_FILE: put the rsync destination (host:path/) on its first line"
	local target
	IFS= read -r target < "$SYNC_TARGET_FILE" || true
	[ -n "$target" ] || die "empty $SYNC_TARGET_FILE: put the rsync destination (host:path/) on its first line"
	rsync "${flags[@]}" --delete --exclude=/.private/ "$WEB_DIR/" "$target"
}

[ $# -ge 1 ] || { usage >&2; exit 1; }
command="$1"
shift
case "$command" in
	add) cmd_add "$@" ;;
	remove) cmd_remove "$@" ;;
	rebuild) cmd_rebuild "$@" ;;
	sync) cmd_sync "$@" ;;
	-h|--help|help) usage ;;
	*) usage >&2; die "unknown command: $command" ;;
esac
