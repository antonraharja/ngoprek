---
paths:
  - "**/*_test.go"
---

# Tests

- Use OpenStore(":memory:") for a database; never a file in the
  working directory. Files go in t.TempDir().
- Use table-driven tests with t.Run for cases of the same function.
- Handler tests go through the full router with net/http/httptest, so
  middleware is tested too.
