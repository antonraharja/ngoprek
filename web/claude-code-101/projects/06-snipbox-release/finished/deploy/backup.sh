#!/usr/bin/env bash
# Online backup of the Snipbox database.
# Usage: backup.sh DATABASE BACKUP_DIR
# Writes BACKUP_DIR/snipbox-YYYYMMDDTHHMMSSZ.db, checks it, prints its path.
set -euo pipefail

if [ $# -ne 2 ]; then
	echo "usage: backup.sh DATABASE BACKUP_DIR" >&2
	exit 2
fi
db="$1"
dir="$2"

if [ ! -f "$db" ]; then
	echo "backup.sh: no database at $db" >&2
	exit 1
fi
if [ ! -d "$dir" ]; then
	echo "backup.sh: no directory $dir" >&2
	exit 1
fi
case "$dir" in
*"'"*)
	echo "backup.sh: the backup directory name must not contain a quote" >&2
	exit 1
	;;
esac

umask 077
out="$dir/snipbox-$(date -u +%Y%m%dT%H%M%SZ).db"

# .backup copies a consistent snapshot while the server keeps running.
sqlite3 "$db" ".backup '$out'"

result="$(sqlite3 "$out" 'PRAGMA integrity_check;')"
if [ "$result" != "ok" ]; then
	echo "backup.sh: integrity check failed for $out: $result" >&2
	exit 1
fi
echo "$out"
