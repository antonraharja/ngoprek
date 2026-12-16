# Snipbox

## Commands

```bash
go build ./...
go vet ./...
go test ./...
go run . -addr localhost:4000 -db snipbox.db
```

## Rules

- Dependencies: standard library and modernc.org/sqlite only. Ask
  before adding any other module.
- -addr and -db are required and have no default values.
- Never convert user input to template.HTML.
- SQL uses ? parameters.
- Do not change a test to make it pass.
- Do not commit unless asked.
- Templates are embedded: restart the server after editing them.
