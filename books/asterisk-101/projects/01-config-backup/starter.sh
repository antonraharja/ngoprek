#!/bin/bash
# Project 01: back up the Asterisk configuration.
# Usage: sudo bash starter.sh <backup folder>

set -eu

[ $# -eq 1 ] || { echo "usage: $0 <backup folder>" >&2; exit 1; }
FOLDER="$1"

# TODO 1: stop with an error if the folder does not exist.

# TODO 2: build the file name, for example asterisk-2026-12-12-0930.tar.gz.
#         date +%F-%H%M prints 2026-12-12-0930.

# TODO 3: pack /etc/asterisk with tar. Only root may read the result,
#         because it contains passwords.

# TODO 4: check that the archive can be read (tar -tzf), and count its files.

# TODO 5: delete archives in the folder that are older than 30 days.

# TODO 6: print the name, the size and the number of files, and write
#         the same line to the system log with logger.
