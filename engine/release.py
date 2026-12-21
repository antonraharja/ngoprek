"""Version and release date of a book, shared by build.py and build_landing.py.

The version is the first line of books/<book>/version. The date is the one on
the changelog.md heading for that version, "## [X.Y.Z] - YYYY-MM-DD". Either is
None when it is missing; no default is invented.
"""

import html
import re
import sys


def book_release(src):
    """(version, date) for the book directory src. A version without a dated
    changelog entry gives a warning and date None."""
    version_file = src / "version"
    if not version_file.is_file():
        return None, None
    version = version_file.read_text(encoding="utf-8").strip() or None
    if version is None:
        return None, None
    changelog = src / "changelog.md"
    text = changelog.read_text(encoding="utf-8") if changelog.is_file() else ""
    m = re.search(rf"^## \[{re.escape(version)}\] - (\d{{4}}-\d{{2}}-\d{{2}})\s*$",
                  text, re.MULTILINE)
    if not m:
        print(f"warning: {src.name}: no dated changelog.md entry for version {version}, "
              f"showing no update date", file=sys.stderr)
        return version, None
    return version, m[1]


def release_html(version, date, strings):
    """'Version X · Updated YYYY-MM-DD' as HTML, from the labels in strings
    (formats/strings.json for one language). Empty when there is no version."""
    if not version:
        return ""
    parts = [f'{html.escape(strings["version"])} {html.escape(version)}']
    if date:
        parts.append(f'{html.escape(strings["updated"])} '
                     f'<time datetime="{date}">{date}</time>')
    return " &middot; ".join(parts)
