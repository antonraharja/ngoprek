#!/usr/bin/env bash
# Builds Snipbox release binaries and a checksum file.
# Usage: build-release.sh OUTDIR
# Run it in the Snipbox repository, on a clean tree at a tag vX.Y.Z
# that matches VERSION. OUTDIR must not exist yet. If it is inside the
# repository, .gitignore must ignore it.
set -euo pipefail

if [ $# -ne 1 ]; then
	echo "usage: build-release.sh OUTDIR" >&2
	exit 2
fi
out="$1"
if [ -e "$out" ]; then
	echo "build-release.sh: $out already exists" >&2
	exit 1
fi

version="$(cat VERSION)"
if [ -n "$(git status --porcelain)" ]; then
	echo "build-release.sh: the working tree has changes; commit or stash them" >&2
	exit 1
fi
tag="$(git describe --tags --exact-match 2>/dev/null || true)"
if [ "$tag" != "v$version" ]; then
	echo "build-release.sh: HEAD is tagged '${tag}', VERSION says $version" >&2
	exit 1
fi

mkdir -p "$out"
# Files in OUTDIR that Git does not ignore make the tree "modified" while
# the later targets are built, and Go then stamps them vcs.modified=true.
top="$(git rev-parse --show-toplevel)"
abs="$(cd "$out" && pwd -P)"
case "$abs/" in
"$top"/*)
	if ! git check-ignore -q "$out/snipbox"; then
		echo "build-release.sh: $out is inside the repository and not ignored; add it to .gitignore" >&2
		rmdir "$out"
		exit 1
	fi
	;;
esac
for target in linux/amd64 linux/arm64 darwin/arm64 windows/amd64; do
	os="${target%/*}"
	arch="${target#*/}"
	name="snipbox-$version-$os-$arch"
	[ "$os" = windows ] && name="$name.exe"
	CGO_ENABLED=0 GOOS="$os" GOARCH="$arch" \
		go build -trimpath -ldflags "-X main.version=$version" -o "$out/$name" .
	echo "built $out/$name"
done
(cd "$out" && sha256sum snipbox-* >SHA256SUMS)
echo "wrote $out/SHA256SUMS"
