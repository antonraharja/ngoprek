#!/bin/bash
# Project 01: back up the Asterisk configuration.
# Usage: sudo bash finished.sh <backup folder>

set -eu

[ $# -eq 1 ] || { echo "usage: $0 <backup folder>" >&2; exit 1; }
FOLDER="$1"
[ -d "$FOLDER" ] || { echo "error: no such folder: $FOLDER" >&2; exit 1; }

# The archive contains passwords: new files are readable by root only.
umask 077

FILE="$FOLDER/asterisk-$(date +%F-%H%M).tar.gz"

# -C / and a path without the first slash: the archive unpacks anywhere.
tar -czf "$FILE" -C / etc/asterisk

# A backup that cannot be read is not a backup.
# On its own line first: in a pipe, bash only looks at the last command.
tar -tzf "$FILE" > /dev/null
COUNT="$(tar -tzf "$FILE" | grep -vc '/$')"

# Keep 30 days. The pattern makes sure only our own archives are deleted.
find "$FOLDER" -maxdepth 1 -name 'asterisk-*.tar.gz' -mtime +30 -delete

SIZE="$(du -h "$FILE" | cut -f1)"
echo "wrote $FILE: $COUNT files, $SIZE"
logger -t asterisk-backup "wrote $FILE: $COUNT files, $SIZE"
