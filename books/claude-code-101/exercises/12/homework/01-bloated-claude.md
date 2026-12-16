# CLAUDE.md for Snipbox

## About this project

Snipbox is a web application written in the Go programming language.
Go is a statically typed, compiled language designed at Google. It is
known for its simplicity and its excellent support for concurrency.
Snipbox lets people save snippets of text and share them with others.
It is a great project and we are excited to have you working on it!

## Technology

- We use Go.
- We use SQLite as our database. SQLite is a small, fast, self-contained
  SQL database engine. It stores the whole database in one file.
- We use the modernc.org/sqlite driver, which is a pure Go port, so no
  cgo is needed.
- We use html/template for HTML. html/template escapes values
  automatically depending on the context (HTML, attributes, URLs, JS).
- We use net/http for the web server.

## Files

- main.go contains the main function.
- store.go contains the store.
- handlers.go contains the handlers.
- store_test.go contains the tests for the store.
- handlers_test.go contains the tests for the handlers.
- templates/ contains the templates.
- static/ contains static files.
- go.mod is the module file.
- go.sum contains checksums.

## How to work

- Always write clean code.
- Always write good tests.
- Follow best practices.
- Make sure the code is secure.
- Be careful.
- Think step by step.
- Write meaningful variable names.

## Commands

To build: go build ./...
To test: go test ./...
To vet: go vet ./...
To run: go run . -addr localhost:4000 -db snipbox.db

## Rules

- Do not add dependencies other than modernc.org/sqlite without asking.
- -addr and -db are required and have no default values.
- Never convert user input to template.HTML.
- SQL must use ? parameters.
- Do not change tests to make them pass.
- Do not commit unless asked.

## Current work

Today I am working on the search feature. The search should look in
the title and the body. Yesterday we fixed the date format.

## Database password

The production database password is hunter2-CHANGE-ME.

## Misc

- Remember to restart the server after editing templates, they are
  embedded.
- Please be concise in your answers.
