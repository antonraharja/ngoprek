#!/usr/bin/env bash
# screenshots.sh: take screenshots of one Snipbox page at three widths with
# headless Chrome, as a logged-in user. The page is fetched with curl and
# the cookie file, saved with a <base> tag so the stylesheet still loads,
# then opened from disk.
#
#   CHROME=google-chrome ./screenshots.sh http://localhost:4000 ana.jar /snippets/1 shots
#
# CHROME names your Chrome or Chromium binary. The cookie file comes from
# curl -c (Chapter 22). The server must keep running while this runs.
set -euo pipefail

: "${CHROME:?set CHROME to your Chrome or Chromium binary}"
if [ $# -ne 4 ]; then
	echo "usage: CHROME=... $0 BASE_URL COOKIE_JAR PATH OUT_DIR" >&2
	exit 2
fi
base="$1"
jar="$2"
path="$3"
shown="$4"
out="$(mkdir -p "$4" && cd "$4" && pwd)"

page="$out/page.html"
curl -s -b "$jar" "$base$path" | sed "s|<head>|<head><base href=\"$base/\">|" > "$page"

for width in 320 768 1280; do
	"$CHROME" --headless=new --disable-gpu --hide-scrollbars \
		--user-data-dir="$out/chrome-profile" \
		--window-size="$width,700" --screenshot="$out/page-$width.png" \
		"file://$page" >/dev/null 2>&1
	echo "wrote $shown/page-$width.png"
done
rm -rf "$out/chrome-profile"
