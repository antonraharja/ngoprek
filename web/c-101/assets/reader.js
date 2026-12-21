/*
 * Reader data kept in this browser only (localStorage key "ngoprek-reader"):
 * read marks, bookmarks, page notes and highlights with optional notes.
 * Nothing is sent to the server. Export writes the same structure to a JSON
 * file; import validates it and merges it into, or replaces, the stored data.
 *
 * Runs on book pages and on the library page. Both carry their settings and
 * interface text in <script type="application/json" id="reader-config">.
 *
 * Stored structure:
 *   { "format": "ngoprek-reader", "version": 1, "owner": name (optional),
 *     "pages": { "<book>/<lang>/<file>.html": {
 *       "title", "bookTitle", "read": ISO date, "bookmark": ISO date,
 *       "note": { "text", "updated": ISO date },
 *       "highlights": [ { "id", "text", "prefix", "suffix", "color",
 *                         "note", "created": ISO date } ] } } }
 *
 * A highlight is anchored by its text and up to CONTEXT characters on each
 * side, not by DOM position, so it survives rebuilds. When the text is no
 * longer on the page the highlight is kept in storage but not shown.
 */
(function () {
  'use strict';

  var KEY = 'ngoprek-reader';
  var FORMAT = 'ngoprek-reader';
  var VERSION = 1;
  var COLORS = ['yellow', 'green', 'blue', 'pink'];
  var CONTEXT = 32;
  var MAX_TEXT = 20000;
  var MAX_OWNER = 200;
  var MAX_IMPORT_BYTES = 10 * 1024 * 1024;
  var KEY_RE = /^[a-z0-9][a-z0-9-]*\/[a-z]{2,3}(-[a-z0-9]+)?\/[A-Za-z0-9._-]+\.html$/;
  var ID_RE = /^[a-z0-9]{1,32}$/;
  var SKIP_WS_PARENTS = /^(UL|OL|DL|TABLE|THEAD|TBODY|TFOOT|TR|DIV|SECTION|ARTICLE|BLOCKQUOTE|DETAILS|FIGURE)$/;

  var cfgEl = document.getElementById('reader-config');
  if (!cfgEl) return;
  var cfg;
  try {
    cfg = JSON.parse(cfgEl.textContent);
  } catch (e) {
    console.error('[ngoprek-reader] invalid reader-config: ' + e.message);
    return;
  }
  var T = cfg.strings || {};

  function logSecurity(event, detail) {
    console.warn('[ngoprek-reader] security: ' + event + (detail ? ': ' + detail : ''));
  }

  function fmt(s, vars) {
    return String(s).replace(/\{(\w+)\}/g, function (m, k) {
      return Object.prototype.hasOwnProperty.call(vars, k) ? String(vars[k]) : m;
    });
  }

  function el(tag, cls, text) {
    var e = document.createElement(tag);
    if (cls) e.className = cls;
    if (text !== undefined) e.textContent = text;
    return e;
  }

  function button(cls, text, onClick) {
    var b = el('button', cls, text);
    b.type = 'button';
    if (onClick) b.addEventListener('click', onClick);
    return b;
  }

  function newId() {
    return Date.now().toString(36) + Math.random().toString(36).slice(2, 8);
  }

  // Toolbar icons, 24x24 stroke paths. On narrow screens the toolbar shows
  // only the icon; the label stays as aria-label and title.
  var ICONS = {
    read: '<circle cx="12" cy="12" r="9"/><path d="m8 12.5 2.8 2.8 5.7-5.8"/>',
    bookmark: '<path d="M6 3.5h12v17l-6-4.2-6 4.2z"/>',
    note: '<path d="M5 3.5h10l4 4v13H5z"/><path d="M15 3.5v4h4M8.5 12h7M8.5 16h7"/>',
    library: '<path d="M4 4.5h4v15H4zM10 4.5h4v15h-4z"/><path d="m15.8 5.4 3.9-1 3.2 14.4-3.9 1z"/>'
  };

  function withIcon(b, icon) {
    var svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
    svg.setAttribute('viewBox', '0 0 24 24');
    svg.setAttribute('aria-hidden', 'true');
    svg.setAttribute('class', 'reader-icon');
    svg.innerHTML = ICONS[icon];
    b.textContent = '';
    b.appendChild(svg);
    b.appendChild(el('span', 'reader-label'));
    return b;
  }

  function setLabel(b, text) {
    var span = b.querySelector('.reader-label');
    if (span) {
      span.textContent = text;
      b.setAttribute('aria-label', text);
      b.title = text;
    } else {
      b.textContent = text;
    }
  }

  function now() {
    return new Date().toISOString();
  }

  // ---------------------------------------------------------------- storage

  function storageAvailable() {
    try {
      localStorage.setItem(KEY + '-probe', '1');
      localStorage.removeItem(KEY + '-probe');
      return true;
    } catch (e) {
      return false;
    }
  }

  function emptyData() {
    return { format: FORMAT, version: VERSION, pages: {} };
  }

  function str(v, max) {
    return typeof v === 'string' ? v.slice(0, max) : '';
  }

  function isoDate(v) {
    if (typeof v !== 'string') return null;
    var t = Date.parse(v);
    return isNaN(t) ? null : new Date(t).toISOString();
  }

  function sanitizeHighlight(h, key) {
    if (!h || typeof h !== 'object' || typeof h.id !== 'string' || !ID_RE.test(h.id) ||
        typeof h.text !== 'string' || !h.text || COLORS.indexOf(h.color) < 0) {
      logSecurity('rejected highlight', key);
      return null;
    }
    var created = isoDate(h.created);
    if (!created) {
      logSecurity('rejected highlight without date', key);
      return null;
    }
    return {
      id: h.id, text: str(h.text, MAX_TEXT), prefix: str(h.prefix, CONTEXT),
      suffix: str(h.suffix, CONTEXT), color: h.color, note: str(h.note, MAX_TEXT),
      created: created
    };
  }

  function sanitizePage(key, p) {
    if (!p || typeof p !== 'object') return null;
    var out = { title: str(p.title, 300), bookTitle: str(p.bookTitle, 300) };
    var read = isoDate(p.read);
    if (read) out.read = read;
    var bookmark = isoDate(p.bookmark);
    if (bookmark) out.bookmark = bookmark;
    if (p.note && typeof p.note === 'object' && typeof p.note.text === 'string' && p.note.text) {
      var updated = isoDate(p.note.updated);
      if (updated) out.note = { text: str(p.note.text, MAX_TEXT), updated: updated };
      else logSecurity('rejected note without date', key);
    }
    if (Array.isArray(p.highlights)) {
      var seen = {};
      out.highlights = [];
      p.highlights.forEach(function (h) {
        var c = sanitizeHighlight(h, key);
        if (c && !seen[c.id]) {
          seen[c.id] = true;
          out.highlights.push(c);
        }
      });
    }
    return isEmptyPage(out) ? null : out;
  }

  // Returns clean data, or null when d is not reader data at all.
  function sanitize(d) {
    if (!d || typeof d !== 'object' || d.format !== FORMAT || d.version !== VERSION ||
        !d.pages || typeof d.pages !== 'object' || Array.isArray(d.pages)) {
      return null;
    }
    var out = emptyData();
    var owner = str(d.owner, MAX_OWNER).trim();
    if (owner) out.owner = owner;
    Object.keys(d.pages).forEach(function (key) {
      if (!KEY_RE.test(key)) {
        logSecurity('rejected page key', key.slice(0, 200));
        return;
      }
      var p = sanitizePage(key, d.pages[key]);
      if (p) out.pages[key] = p;
    });
    return out;
  }

  function isEmptyPage(p) {
    return !p.read && !p.bookmark && !p.note && !(p.highlights && p.highlights.length);
  }

  function load() {
    var raw;
    try {
      raw = localStorage.getItem(KEY);
    } catch (e) {
      return emptyData();
    }
    if (!raw) return emptyData();
    try {
      var d = sanitize(JSON.parse(raw));
      if (d) return d;
    } catch (e) { /* reported below */ }
    logSecurity('stored data is not valid reader data, ignoring it');
    return emptyData();
  }

  function save(d) {
    try {
      localStorage.setItem(KEY, JSON.stringify(d));
      return true;
    } catch (e) {
      console.error('[ngoprek-reader] save failed: ' + e.name);
      return false;
    }
  }

  function earlier(a, b) {
    if (!a) return b;
    if (!b) return a;
    return a < b ? a : b;
  }

  // Adds src to dst. The owner name is taken only when dst has none. Read
  // and bookmark dates keep the earlier one, a note keeps the newer one,
  // highlights are joined by id.
  function merge(dst, src) {
    if (!dst.owner && src.owner) dst.owner = src.owner;
    Object.keys(src.pages).forEach(function (key) {
      var s = src.pages[key];
      var d = dst.pages[key];
      if (!d) {
        dst.pages[key] = s;
        return;
      }
      d.title = d.title || s.title;
      d.bookTitle = d.bookTitle || s.bookTitle;
      var read = earlier(d.read, s.read);
      if (read) d.read = read;
      var bookmark = earlier(d.bookmark, s.bookmark);
      if (bookmark) d.bookmark = bookmark;
      if (s.note && (!d.note || s.note.updated > d.note.updated)) d.note = s.note;
      if (s.highlights && s.highlights.length) {
        d.highlights = d.highlights || [];
        var ids = {};
        d.highlights.forEach(function (h) { ids[h.id] = true; });
        s.highlights.forEach(function (h) {
          if (!ids[h.id]) d.highlights.push(h);
        });
      }
    });
    return dst;
  }

  if (!storageAvailable()) {
    var host = document.getElementById('reader-library');
    if (host) host.appendChild(el('p', 'reader-warning', T.storage_unavailable));
    return;
  }

  if (cfg.page) bookPage(cfg.page);
  else if (document.getElementById('reader-library')) libraryPage();

  // -------------------------------------------------------------- book page

  function bookPage(page) {
    var pageKey = page.book + '/' + page.lang + '/' + page.file;
    if (!KEY_RE.test(pageKey)) {
      console.error('[ngoprek-reader] unexpected page key: ' + pageKey);
      return;
    }
    var main = document.querySelector('main');
    var article = main && main.querySelector('article');
    if (!article) return;

    function current(d) {
      return d.pages[pageKey] || null;
    }

    // Applies fn to this page's record in freshly loaded data, so changes
    // made in another tab are not overwritten.
    function update(fn) {
      var d = load();
      var p = d.pages[pageKey] || { title: '', bookTitle: '' };
      p.title = page.title;
      p.bookTitle = page.bookTitle;
      fn(p);
      if (isEmptyPage(p)) delete d.pages[pageKey];
      else d.pages[pageKey] = p;
      save(d);
      renderState();
      return p;
    }

    // ---- toolbar
    var bar = el('div', 'reader-ui reader-bar');
    var readBtn = button('reader-btn', '', function () {
      update(function (p) {
        if (p.read) delete p.read;
        else p.read = now();
      });
    });
    var bookmarkBtn = button('reader-btn', '', function () {
      update(function (p) {
        if (p.bookmark) delete p.bookmark;
        else p.bookmark = now();
      });
    });
    var noteBtn = button('reader-btn', T.note, function () {
      notePanel.hidden = !notePanel.hidden;
      noteBtn.setAttribute('aria-expanded', String(!notePanel.hidden));
      if (!notePanel.hidden) noteArea.focus();
    });
    noteBtn.setAttribute('aria-expanded', 'false');
    var libLink = el('a', 'reader-btn reader-lib');
    libLink.href = cfg.library;
    withIcon(readBtn, 'read');
    withIcon(bookmarkBtn, 'bookmark');
    withIcon(noteBtn, 'note');
    withIcon(libLink, 'library');
    setLabel(noteBtn, T.note);
    setLabel(libLink, T.library);
    bar.appendChild(readBtn);
    bar.appendChild(bookmarkBtn);
    bar.appendChild(noteBtn);
    bar.appendChild(libLink);

    // ---- page note
    var notePanel = el('div', 'reader-ui reader-note');
    notePanel.hidden = true;
    var noteArea = el('textarea');
    noteArea.placeholder = T.note_placeholder;
    noteArea.setAttribute('aria-label', T.note_placeholder);
    noteArea.rows = 5;
    noteArea.maxLength = MAX_TEXT;
    var noteStatus = el('span', 'reader-status');
    noteStatus.setAttribute('aria-live', 'polite');
    var noteDelete = button('reader-btn', T.delete, function () {
      noteArea.value = '';
      saveNote();
    });
    var noteClose = button('reader-btn', T.close, function () {
      notePanel.hidden = true;
      noteBtn.setAttribute('aria-expanded', 'false');
      noteBtn.focus();
    });
    var noteActions = el('div', 'reader-actions');
    noteActions.appendChild(noteStatus);
    noteActions.appendChild(noteDelete);
    noteActions.appendChild(noteClose);
    notePanel.appendChild(noteArea);
    notePanel.appendChild(noteActions);

    var noteTimer = null;
    function saveNote() {
      clearTimeout(noteTimer);
      noteTimer = null;
      var text = noteArea.value;
      update(function (p) {
        if (text.trim()) p.note = { text: text, updated: now() };
        else delete p.note;
      });
      noteStatus.textContent = T.saved;
    }
    noteArea.addEventListener('input', function () {
      noteStatus.textContent = '';
      clearTimeout(noteTimer);
      noteTimer = setTimeout(saveNote, 500);
    });
    noteArea.addEventListener('blur', function () {
      if (noteTimer) saveNote();
    });

    var notice = el('p', 'reader-ui reader-notice');
    notice.hidden = true;

    main.insertBefore(bar, article);
    main.insertBefore(notePanel, article);
    main.insertBefore(notice, article);

    // ---- second read button at the end of the page
    var endBar = el('div', 'reader-ui reader-bar reader-bar-end');
    var endReadBtn = button('reader-btn', '', function () { readBtn.click(); });
    endBar.appendChild(endReadBtn);
    article.parentNode.insertBefore(endBar, article.nextSibling);

    function renderState() {
      var p = current(load()) || {};
      [readBtn, endReadBtn].forEach(function (b) {
        setLabel(b, p.read ? T.mark_unread : T.mark_read);
        b.setAttribute('aria-pressed', p.read ? 'true' : 'false');
      });
      setLabel(bookmarkBtn, p.bookmark ? T.unbookmark : T.bookmark);
      bookmarkBtn.setAttribute('aria-pressed', p.bookmark ? 'true' : 'false');
      noteBtn.classList.toggle('has-note', !!p.note);
      if (document.activeElement !== noteArea) {
        noteArea.value = p.note ? p.note.text : '';
      }
      renderSidebar();
    }

    function renderSidebar() {
      var pages = load().pages;
      document.querySelectorAll('aside.sidebar a[href]').forEach(function (a) {
        var href = a.getAttribute('href');
        if (!/^[A-Za-z0-9._-]+\.html$/.test(href)) return;
        var p = pages[page.book + '/' + page.lang + '/' + href];
        a.classList.toggle('is-read', !!(p && p.read));
        a.classList.toggle('is-bookmarked', !!(p && p.bookmark));
      });
    }

    // ---- highlights

    function textIndex() {
      var walker = document.createTreeWalker(article, NodeFilter.SHOW_TEXT, {
        acceptNode: function (n) {
          var parent = n.parentNode;
          if (parent.closest && parent.closest('button, svg, script, style, .reader-ui')) {
            return NodeFilter.FILTER_REJECT;
          }
          return NodeFilter.FILTER_ACCEPT;
        }
      });
      var nodes = [], starts = [], parts = [], pos = 0, n;
      while ((n = walker.nextNode())) {
        nodes.push(n);
        starts.push(pos);
        parts.push(n.data);
        pos += n.data.length;
      }
      return { nodes: nodes, starts: starts, text: parts.join('') };
    }

    function rangeOffsets(idx, range) {
      var s = -1, e = -1;
      for (var i = 0; i < idx.nodes.length; i++) {
        var n = idx.nodes[i];
        if (!range.intersectsNode(n)) continue;
        var a = n === range.startContainer ? range.startOffset : 0;
        var b = n === range.endContainer ? range.endOffset : n.data.length;
        if (s < 0) s = idx.starts[i] + a;
        e = idx.starts[i] + b;
      }
      if (s < 0) return null;
      while (s < e && /\s/.test(idx.text[s])) s++;
      while (e > s && /\s/.test(idx.text[e - 1])) e--;
      return e > s ? [s, e] : null;
    }

    function commonTail(a, b) {
      var n = 0;
      while (n < a.length && n < b.length && a[a.length - 1 - n] === b[b.length - 1 - n]) n++;
      return n;
    }

    function commonHead(a, b) {
      var n = 0;
      while (n < a.length && n < b.length && a[n] === b[n]) n++;
      return n;
    }

    function locate(idx, h) {
      var text = idx.text, best = -1, bestScore = -1, from = 0, i;
      while ((i = text.indexOf(h.text, from)) !== -1) {
        var end = i + h.text.length;
        var score = commonTail(text.slice(Math.max(0, i - CONTEXT), i), h.prefix) +
                    commonHead(text.slice(end, end + CONTEXT), h.suffix);
        if (score > bestScore) {
          bestScore = score;
          best = i;
        }
        from = i + 1;
      }
      return best < 0 ? null : [best, best + h.text.length];
    }

    function decorate(m, h) {
      m.className = 'hl hl-' + h.color + (h.note ? ' hl-note' : '');
      if (h.note) m.title = h.note;
      else m.removeAttribute('title');
    }

    function wrap(idx, s, e, h) {
      var first = true;
      for (var i = 0; i < idx.nodes.length; i++) {
        var n = idx.nodes[i], ns = idx.starts[i], ne = ns + n.data.length;
        if (ne <= s || ns >= e) continue;
        var target = n;
        var b = Math.min(e, ne) - ns, a = Math.max(s, ns) - ns;
        if (b < target.data.length) target.splitText(b);
        if (a > 0) target = target.splitText(a);
        if (!/\S/.test(target.data) && SKIP_WS_PARENTS.test(target.parentNode.nodeName)) continue;
        var m = document.createElement('mark');
        m.setAttribute('data-hl', h.id);
        if (first) {
          m.id = 'hl-' + h.id;
          first = false;
        }
        decorate(m, h);
        target.parentNode.insertBefore(m, target);
        m.appendChild(target);
      }
    }

    function marksOf(id) {
      return article.querySelectorAll('mark[data-hl="' + id + '"]');
    }

    function unwrap(id) {
      marksOf(id).forEach(function (m) {
        var parent = m.parentNode;
        while (m.firstChild) parent.insertBefore(m.firstChild, m);
        parent.removeChild(m);
        parent.normalize();
      });
    }

    function applyHighlight(h) {
      var idx = textIndex();
      var pos = locate(idx, h);
      if (!pos) return false;
      wrap(idx, pos[0], pos[1], h);
      return true;
    }

    function findHighlight(id) {
      var p = current(load());
      if (!p || !p.highlights) return null;
      for (var i = 0; i < p.highlights.length; i++) {
        if (p.highlights[i].id === id) return p.highlights[i];
      }
      return null;
    }

    function changeHighlight(id, fn) {
      var result = null;
      update(function (p) {
        p.highlights = (p.highlights || []).filter(function (h) {
          if (h.id !== id) return true;
          result = fn(h);
          return result !== null;
        });
        if (!p.highlights.length) delete p.highlights;
      });
      return result;
    }

    function createHighlight(range, color) {
      var idx = textIndex();
      var pos = rangeOffsets(idx, range);
      if (!pos) return null;
      var h = {
        id: newId(), text: idx.text.slice(pos[0], pos[1]),
        prefix: idx.text.slice(Math.max(0, pos[0] - CONTEXT), pos[0]),
        suffix: idx.text.slice(pos[1], pos[1] + CONTEXT),
        color: color, note: '', created: now()
      };
      if (h.text.length > MAX_TEXT) return null;
      update(function (p) {
        p.highlights = p.highlights || [];
        p.highlights.push(h);
      });
      wrap(idx, pos[0], pos[1], h);
      return h;
    }

    // ---- popover: colors, note, remove

    var pop = el('div', 'reader-ui reader-pop');
    pop.hidden = true;
    pop.setAttribute('role', 'dialog');
    var swatches = el('div', 'reader-swatches');
    COLORS.forEach(function (c) {
      var s = button('reader-swatch hl-' + c, '', function () { pickColor(c); });
      s.setAttribute('aria-label', T[c]);
      s.title = T[c];
      swatches.appendChild(s);
    });
    var popNoteBtn = button('reader-btn', T.add_note, function () { openHighlightNote(); });
    var popRemoveBtn = button('reader-btn', T.remove_highlight, function () {
      if (!popState.id) return;
      unwrap(popState.id);
      changeHighlight(popState.id, function () { return null; });
      hidePop();
    });
    var popNote = el('div', 'reader-pop-note');
    popNote.hidden = true;
    var popArea = el('textarea');
    popArea.rows = 3;
    popArea.maxLength = MAX_TEXT;
    popArea.placeholder = T.highlight_note_placeholder;
    popArea.setAttribute('aria-label', T.highlight_note_placeholder);
    var popSave = button('reader-btn', T.save, function () {
      var text = popArea.value.trim() ? popArea.value : '';
      var id = popState.id;
      var h = changeHighlight(id, function (x) {
        x.note = text;
        return x;
      });
      if (h) marksOf(id).forEach(function (m) { decorate(m, h); });
      hidePop();
    });
    var popActions = el('div', 'reader-actions');
    popActions.appendChild(popSave);
    popNote.appendChild(popArea);
    popNote.appendChild(popActions);
    var popRow = el('div', 'reader-pop-row');
    popRow.appendChild(swatches);
    popRow.appendChild(popNoteBtn);
    popRow.appendChild(popRemoveBtn);
    pop.appendChild(popRow);
    pop.appendChild(popNote);
    document.body.appendChild(pop);

    // range: a selection to highlight; id: an existing highlight.
    var popState = { range: null, id: null };

    pop.addEventListener('mousedown', function (ev) {
      if (ev.target !== popArea) ev.preventDefault();
    });

    function placePop(rect) {
      pop.hidden = false;
      var w = pop.offsetWidth;
      var left = Math.min(Math.max(8, rect.left), document.documentElement.clientWidth - w - 8);
      pop.style.left = (left + window.scrollX) + 'px';
      pop.style.top = (rect.bottom + window.scrollY + 8) + 'px';
    }

    function showForSelection(range) {
      popState = { range: range.cloneRange(), id: null };
      popNote.hidden = true;
      popRemoveBtn.hidden = true;
      popNoteBtn.hidden = false;
      swatches.querySelectorAll('.reader-swatch').forEach(function (s) {
        s.setAttribute('aria-pressed', 'false');
      });
      placePop(range.getBoundingClientRect());
    }

    function showForHighlight(id, rect) {
      var h = findHighlight(id);
      if (!h) return;
      popState = { range: null, id: id };
      popNote.hidden = true;
      popRemoveBtn.hidden = false;
      popNoteBtn.hidden = false;
      swatches.querySelectorAll('.reader-swatch').forEach(function (s, i) {
        s.setAttribute('aria-pressed', COLORS[i] === h.color ? 'true' : 'false');
      });
      placePop(rect);
    }

    function hidePop() {
      pop.hidden = true;
      popState = { range: null, id: null };
    }

    function pickColor(color) {
      if (popState.range) {
        var h = createHighlight(popState.range, color);
        window.getSelection().removeAllRanges();
        hidePop();
        return h;
      }
      if (popState.id) {
        var id = popState.id;
        var changed = changeHighlight(id, function (x) {
          x.color = color;
          return x;
        });
        if (changed) marksOf(id).forEach(function (m) { decorate(m, changed); });
        hidePop();
      }
      return null;
    }

    function openHighlightNote() {
      if (popState.range) {
        var rect = popState.range.getBoundingClientRect();
        var h = pickColor(COLORS[0]);
        if (!h) return;
        showForHighlight(h.id, rect);
      }
      var cur = findHighlight(popState.id);
      if (!cur) return;
      popArea.value = cur.note || '';
      popNote.hidden = false;
      popArea.focus();
    }

    function selectionInArticle() {
      var sel = window.getSelection();
      if (!sel || sel.isCollapsed || !sel.rangeCount) return null;
      var range = sel.getRangeAt(0);
      if (!article.contains(range.commonAncestorContainer)) return null;
      var anc = range.commonAncestorContainer;
      var elAnc = anc.nodeType === 1 ? anc : anc.parentNode;
      if (elAnc.closest('svg, button, .reader-ui')) return null;
      if (!range.toString().trim()) return null;
      return range;
    }

    var selTimer = null;
    function checkSelection() {
      clearTimeout(selTimer);
      selTimer = setTimeout(function () {
        var range = selectionInArticle();
        if (range) showForSelection(range);
        else if (popState.range) hidePop();
      }, 200);
    }
    document.addEventListener('mouseup', checkSelection);
    document.addEventListener('keyup', function (ev) {
      if (ev.key === 'Escape') {
        hidePop();
        return;
      }
      if (ev.shiftKey) checkSelection();
    });
    document.addEventListener('selectionchange', function () {
      if (pop.contains(document.activeElement)) return;
      checkSelection();
    });

    article.addEventListener('click', function (ev) {
      var m = ev.target.closest && ev.target.closest('mark.hl');
      if (!m) return;
      var sel = window.getSelection();
      if (sel && !sel.isCollapsed) return;
      var id = m.getAttribute('data-hl');
      if (ID_RE.test(id)) showForHighlight(id, m.getBoundingClientRect());
    });

    document.addEventListener('mousedown', function (ev) {
      if (!pop.hidden && !pop.contains(ev.target) &&
          !(ev.target.closest && ev.target.closest('mark.hl'))) {
        hidePop();
      }
    });

    // ---- initial render

    var stored = current(load());
    var missing = 0;
    if (stored && stored.highlights) {
      stored.highlights.forEach(function (h) {
        if (!applyHighlight(h)) missing++;
      });
    }
    if (missing) {
      notice.textContent = fmt(T.not_found_count, { n: missing });
      notice.hidden = false;
    }
    var hash = location.hash.slice(1);
    if (/^hl-[a-z0-9]{1,32}$/.test(hash)) {
      var target = document.getElementById(hash);
      if (target) target.scrollIntoView({ block: 'center' });
      else {
        notice.textContent = T.not_found;
        notice.hidden = false;
      }
    }
    renderState();

    window.addEventListener('storage', function (ev) {
      if (ev.key === KEY) renderState();
    });
  }

  // ----------------------------------------------------------- library page

  function libraryPage() {
    var host = document.getElementById('reader-library');
    var outline = null;   // "/<book>/<lang>/" -> { name, title, pages: [paths] }
    var status = el('p', 'reader-status');
    status.setAttribute('aria-live', 'polite');
    var list = el('div', 'reader-list');

    var tools = el('div', 'reader-tools');
    var fileInput = el('input');
    fileInput.type = 'file';
    fileInput.accept = 'application/json,.json';
    fileInput.hidden = true;
    var importMode = 'merge';
    tools.appendChild(button('reader-btn', T.export, exportData));
    tools.appendChild(button('reader-btn', T.import_merge, function () {
      importMode = 'merge';
      fileInput.click();
    }));
    tools.appendChild(button('reader-btn', T.import_replace, function () {
      importMode = 'replace';
      fileInput.click();
    }));
    tools.appendChild(button('reader-btn reader-danger', T.clear_all, function () {
      if (!window.confirm(T.confirm_clear)) return;
      save(emptyData());
      render();
    }));
    tools.appendChild(fileInput);
    fileInput.addEventListener('change', function () {
      var f = fileInput.files && fileInput.files[0];
      fileInput.value = '';
      if (f) importFile(f, importMode);
    });

    // Owner name: a label for whose library this is, saved as typed.
    var ownerBox = el('div', 'reader-owner');
    var ownerLabel = el('label', null, T.owner_label);
    ownerLabel.htmlFor = 'reader-owner';
    var ownerInput = el('input');
    ownerInput.type = 'text';
    ownerInput.id = 'reader-owner';
    ownerInput.maxLength = MAX_OWNER;
    ownerInput.autocomplete = 'name';
    ownerInput.placeholder = T.owner_placeholder;
    var ownerStatus = el('span', 'reader-status');
    ownerStatus.setAttribute('aria-live', 'polite');
    ownerBox.appendChild(ownerLabel);
    ownerBox.appendChild(ownerInput);
    ownerBox.appendChild(ownerStatus);
    var ownerTimer = null;
    function saveOwner() {
      clearTimeout(ownerTimer);
      ownerTimer = null;
      var d = load();
      var name = ownerInput.value.trim().slice(0, MAX_OWNER);
      if (name) d.owner = name;
      else delete d.owner;
      if (save(d)) ownerStatus.textContent = T.saved;
    }
    ownerInput.addEventListener('input', function () {
      ownerStatus.textContent = '';
      clearTimeout(ownerTimer);
      ownerTimer = setTimeout(saveOwner, 500);
    });
    ownerInput.addEventListener('blur', function () {
      if (ownerTimer) saveOwner();
    });

    host.appendChild(el('p', 'reader-intro', T.intro));
    host.appendChild(ownerBox);
    host.appendChild(tools);
    host.appendChild(status);
    host.appendChild(list);

    function exportData() {
      var d = load();
      var out = { format: FORMAT, version: VERSION, exported: now() };
      if (d.owner) out.owner = d.owner;
      out.pages = d.pages;
      var blob = new Blob([JSON.stringify(out, null, 1) + '\n'], { type: 'application/json' });
      var url = URL.createObjectURL(blob);
      var a = el('a');
      a.href = url;
      a.download = 'ngoprek-reader-' + now().slice(0, 10) + '.json';
      document.body.appendChild(a);
      a.click();
      document.body.removeChild(a);
      setTimeout(function () { URL.revokeObjectURL(url); }, 1000);
    }

    function importFile(file, mode) {
      if (file.size > MAX_IMPORT_BYTES) {
        logSecurity('import rejected, file too large', file.size + ' bytes');
        status.textContent = T.import_failed;
        return;
      }
      var reader = new FileReader();
      reader.onload = function () {
        var parsed = null;
        try {
          parsed = sanitize(JSON.parse(reader.result));
        } catch (e) {
          parsed = null;
        }
        if (!parsed) {
          logSecurity('import rejected, not reader data', file.name);
          status.textContent = T.import_failed;
          return;
        }
        if (mode === 'replace' && !window.confirm(T.confirm_replace)) return;
        var d = mode === 'replace' ? parsed : merge(load(), parsed);
        save(d);
        status.textContent = fmt(T.import_done, { n: Object.keys(parsed.pages).length });
        render();
      };
      reader.onerror = function () {
        status.textContent = T.import_failed;
      };
      reader.readAsText(file);
    }

    function change(key, fn) {
      var d = load();
      var p = d.pages[key];
      if (!p) return;
      fn(p);
      if (isEmptyPage(p)) delete d.pages[key];
      save(d);
      render();
    }

    function pageLink(key, p, hash) {
      var a = el('a', null, p.title || key);
      a.href = '/' + key + (hash || '');
      return a;
    }

    function removeBtn(text, fn) {
      return button('reader-btn reader-small', text, fn);
    }

    function section(title, items) {
      if (!items.length) return null;
      var s = el('section', 'reader-section');
      s.appendChild(el('h3', null, title));
      var ul = el('ul');
      items.forEach(function (li) { ul.appendChild(li); });
      s.appendChild(ul);
      return s;
    }

    // Groups stored pages by book and language, in books.json order when
    // it has loaded, else by key.
    function groups(pages) {
      var byGroup = {};
      Object.keys(pages).sort().forEach(function (key) {
        var parts = key.split('/');
        var g = '/' + parts[0] + '/' + parts[1] + '/';
        (byGroup[g] = byGroup[g] || []).push(key);
      });
      var order = Object.keys(byGroup);
      if (outline) {
        var known = Object.keys(outline);
        order.sort(function (a, b) {
          var ia = known.indexOf(a), ib = known.indexOf(b);
          return (ia < 0 ? 1e9 : ia) - (ib < 0 ? 1e9 : ib) || (a < b ? -1 : 1);
        });
        order.forEach(function (g) {
          if (!outline[g]) return;
          var seq = outline[g].pages;
          byGroup[g].sort(function (a, b) {
            var ia = seq.indexOf('/' + a), ib = seq.indexOf('/' + b);
            return (ia < 0 ? 1e9 : ia) - (ib < 0 ? 1e9 : ib) || (a < b ? -1 : 1);
          });
        });
      }
      return order.map(function (g) { return { path: g, keys: byGroup[g] }; });
    }

    function render() {
      var data = load();
      var pages = data.pages;
      if (document.activeElement !== ownerInput) ownerInput.value = data.owner || '';
      list.textContent = '';
      var gs = groups(pages);
      if (!gs.length) {
        list.appendChild(el('p', 'reader-empty', T.empty));
        return;
      }
      gs.forEach(function (g) {
        var info = outline && outline[g.path];
        var first = pages[g.keys[0]];
        var box = el('section', 'reader-book');
        var h2 = el('h2');
        var bookLink = el('a', null, (info && info.title) || first.bookTitle || g.path);
        bookLink.href = g.path;
        h2.appendChild(bookLink);
        if (info && info.langName) h2.appendChild(el('span', 'reader-lang', info.langName));
        box.appendChild(h2);
        if (info) {
          var readCount = info.pages.filter(function (u) {
            var p = pages[u.slice(1)];
            return p && p.read;
          }).length;
          var prog = el('div', 'reader-progress');
          var meter = el('progress');
          meter.max = info.pages.length;
          meter.value = readCount;
          prog.appendChild(meter);
          prog.appendChild(el('span', null, fmt(T.progress, { read: readCount, total: info.pages.length })));
          box.appendChild(prog);
        }

        var bookmarks = [], notes = [], highlights = [], read = [];
        g.keys.forEach(function (key) {
          var p = pages[key];
          if (p.bookmark) {
            var li = el('li');
            li.appendChild(pageLink(key, p));
            li.appendChild(removeBtn(T.unbookmark, function () {
              change(key, function (x) { delete x.bookmark; });
            }));
            bookmarks.push(li);
          }
          if (p.note) {
            var ln = el('li');
            ln.appendChild(pageLink(key, p));
            ln.appendChild(removeBtn(T.delete, function () {
              change(key, function (x) { delete x.note; });
            }));
            ln.appendChild(el('div', 'reader-note-text', p.note.text));
            notes.push(ln);
          }
          (p.highlights || []).forEach(function (h) {
            var lh = el('li');
            lh.appendChild(pageLink(key, p, '#hl-' + h.id));
            lh.appendChild(removeBtn(T.remove_highlight, function () {
              change(key, function (x) {
                x.highlights = x.highlights.filter(function (y) { return y.id !== h.id; });
                if (!x.highlights.length) delete x.highlights;
              });
            }));
            var q = el('blockquote', 'reader-hl hl-' + h.color);
            q.appendChild(el('span', null, h.text));
            lh.appendChild(q);
            if (h.note) lh.appendChild(el('div', 'reader-note-text', h.note));
            highlights.push(lh);
          });
          if (p.read) {
            var lr = el('li');
            lr.appendChild(pageLink(key, p));
            lr.appendChild(removeBtn(T.mark_unread, function () {
              change(key, function (x) { delete x.read; });
            }));
            read.push(lr);
          }
        });
        [[T.bookmarks, bookmarks], [T.notes, notes], [T.highlights, highlights],
         [T.read_pages, read]].forEach(function (pair) {
          var s = section(pair[0], pair[1]);
          if (s) box.appendChild(s);
        });
        list.appendChild(box);
      });
    }

    render();
    window.addEventListener('storage', function (ev) {
      if (ev.key === KEY) render();
    });

    if (cfg.books && window.fetch) {
      fetch(cfg.books, { credentials: 'same-origin' }).then(function (r) {
        if (!r.ok) throw new Error('HTTP ' + r.status);
        return r.json();
      }).then(function (data) {
        var o = {};
        (data.books || []).forEach(function (b) {
          (b.languages || []).forEach(function (l) {
            var g = '/' + b.id + '/' + l.code + '/';
            o[g] = {
              title: b.title, langName: l.name,
              pages: (l.pages || []).map(function (pg) {
                try { return new URL(pg.url, location.href).pathname; } catch (e) { return ''; }
              })
            };
          });
        });
        outline = o;
        render();
      }).catch(function (e) {
        console.warn('[ngoprek-reader] could not load ' + cfg.books + ': ' + e.message);
      });
    }
  }
})();
