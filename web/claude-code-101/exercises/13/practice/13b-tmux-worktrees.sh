#!/usr/bin/env bash
# Chapter 13b: opens a tmux session with one window per worktree of a
# repository. Each window is a shell in that worktree's folder, named
# after its branch. Starts no Claude session: run "claude" yourself in
# the windows where you want one.
#
# Usage: bash 13b-tmux-worktrees.sh <repository-folder> <session-name>
# Come back later with: tmux attach -t <session-name>
set -euo pipefail

if [ $# -ne 2 ]; then
	echo "usage: bash 13b-tmux-worktrees.sh <repository-folder> <session-name>" >&2
	exit 2
fi
repo="$1"
session="$2"

if ! command -v tmux >/dev/null; then
	echo "error: tmux is not installed" >&2
	exit 1
fi
if tmux has-session -t "=$session" 2>/dev/null; then
	echo "error: tmux session $session already exists: tmux attach -t $session" >&2
	exit 1
fi
list="$(git -C "$repo" worktree list --porcelain)"

path=""
created=no
open_window() {
	# A folder deleted by hand is still listed until "git worktree prune".
	if [ ! -d "$path" ]; then
		echo "skipped, folder is missing: $path" >&2
		return
	fi
	if [ "$created" = no ]; then
		tmux new-session -d -s "$session" -n "$1" -c "$path"
		created=yes
	else
		tmux new-window -d -t "=$session:" -n "$1" -c "$path"
	fi
}

while IFS= read -r line; do
	case "$line" in
	"worktree "*) path="${line#worktree }" ;;
	"branch refs/heads/"*) open_window "${line#branch refs/heads/}" ;;
	detached) open_window detached ;;
	esac
done <<< "$list"

if [ "$created" = no ]; then
	echo "error: no worktree folder found" >&2
	exit 1
fi
tmux list-windows -t "=$session" -F '#{window_index} #{window_name} #{pane_start_path}'
echo "Open it with: tmux attach -t $session"
