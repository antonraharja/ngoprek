---
paths:
  - "deploy/**"
---

# Deployment files

- Paths and addresses in these files (/usr/local/bin, /var/lib/snipbox,
  /var/backups/snipbox, 127.0.0.1:4000, snipbox.example.com) are the
  book's example. Do not change them unless asked, and do not invent
  new ones.
- Snipbox runs behind Caddy with HTTPS, so the unit passes
  -secure-cookies. The app listens on 127.0.0.1 only.
- No secrets in unit files or the Caddyfile. Values that must stay
  private go in an EnvironmentFile readable only by root.
