Chapter 23 solutions: templates and stylesheet for Snipbox v2.

Copy templates/*.html over the templates of a copy of
projects/04-snipbox-v2/finished/, and static/style.css over its
static/style.css. The Go code does not change.

Changes:
- base.html: aria-label on the header nav; the problems block is a
  div with role="alert" and id="problems"; a "time" block that prints
  a <time> element with "UTC".
- home.html, view.html: times through the "time" block; aria-label on
  the pager nav.
- new.html, login.html, register.html: aria-describedby="problems" on
  the form when there are problems.
- register.html: the password label says bytes, as the server counts.
- style.css: the header and its nav wrap at narrow widths; the
  problems block has a left border.

header-320-fixed.png: the snippet page at 320 px, logged in with a
21-character name, with this stylesheet.
