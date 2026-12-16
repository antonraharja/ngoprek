---
paths:
  - "store.go"
---

# The store

- SQL uses `?` parameters. Never build SQL text from user input,
  including `ORDER BY` columns and `LIMIT` values.
- Text from a user that goes into `LIKE` passes through `escapeLike`
  and the query has `ESCAPE '\'`.
- Wrap errors with the operation: `fmt.Errorf("insert snippet: %w", err)`.
- `sql.ErrNoRows` becomes `ErrNotFound`; callers never see `database/sql`
  errors by type.
- Schema changes need a migration for existing databases. Ask before
  changing `schema`.
