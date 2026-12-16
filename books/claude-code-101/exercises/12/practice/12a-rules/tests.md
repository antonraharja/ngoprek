---
paths:
  - "**/*_test.go"
---

# Tests

- Store tests open `OpenStore(":memory:")`. Handler tests use
  `net/http/httptest` through `app.routes()`, not single handlers.
- Tests do not write files outside `t.TempDir()`.
- Several cases of one behaviour are a table test with `t.Run`.
- No `time.Sleep` to wait for something. If a test needs time to pass,
  make the time a parameter.
- Do not change a test to make it pass. If a test looks wrong, say why
  and stop.
