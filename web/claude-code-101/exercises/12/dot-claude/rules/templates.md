---
paths:
  - "templates/**/*.html"
---

# Templates

- Use html/template escaping. Never convert user input to template.HTML.
- No inline <script> or style attributes: the Content-Security-Policy
  allows only files from /static/.
- No CDN links. CSS and images go in static/.
