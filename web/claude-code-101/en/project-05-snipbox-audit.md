# Part 6 project: Audit Snipbox

Chapters 25 to 29 worked through the weekend version of Snipbox one
topic at a time. This project is the same audit from start to end, as
one piece of work, with a written result that someone else could check.

## What to do

1. **Set up** the audit repository with
   `exercises/25/setup-audit-repo.sh`: v2 on `main`, pushed to a local
   `origin`; the weekend on the branch `weekend`.
2. **Scan** with the tools (`go vet`, `staticcheck`, `govulncheck`,
   `go test -race`), then with Claude: a stability scan and a security
   review, in plan mode.
3. **Write `findings.md`** in the repository: one table, every finding
   with a status. Verify each one with a request, a test or a command,
   and mark it `confirmed` or `rejected` with the reason.
4. **Handle the secrets**: stop tracking `.env`, add it to `.gitignore`,
   write down what would have to be rotated. Rewrite the history on a
   mirror clone, and check with `git log --all -S` that nothing is left.
5. **Update the toolchain** until `govulncheck ./...` reports no
   vulnerabilities.
6. **Fix** every confirmed finding: regression test first, one prompt and
   one commit per finding. For each finding, write down whether you fixed
   it, removed the feature, or accepted it, and why.
7. **Add security logging** with `log/slog` and the events of Chapter 29,
   and a test that no password or cookie reaches the log.
8. **Scan again**, and run `exercises/26/requests.sh` against the result.

## Files

In `projects/05-snipbox-audit/`:

- `starter/`: the weekend version. `dot-env` is the `.env` file it
  committed.
- `prompts.txt`: the prompts of the audit in order.
- `findings.md`: the answer key, with ten findings, their reproductions
  and fixes. Do not open it until your own `findings.md` is written.
- `finished/`: v3, one possible result, with its `CLAUDE.md` and
  `readme.md`.

From the chapters: `exercises/25/` (scripts for the leak and the slow
client), `exercises/26/requests.sh`, `exercises/28/regression_test.go`
and `exercises/28/fixes.patch.txt`, `exercises/29/security_log_test.go`.

## Compare with the answer key

When your list is done, compare it with `findings.md`:

- **Findings you missed.** For each, find out why: a category your prompt
  did not name, a tool you did not run, a claim you rejected too quickly.
  Change your prompt for next time.
- **Findings the key does not have.** Check them again. If they hold,
  they are findings; the key is not complete either. The problems of v2
  that Chapter 26 found (no rate limit, failed logins that reveal names,
  no security headers, no server timeouts) are not in the key's table,
  because they were not weekend changes; v3 fixes them anyway.
- **Different severities.** Write down your reason. Severity is a
  judgement; an unexplained one is not.

## Hints

- Ask for findings in a fixed format from the start. Merging three
  free-form replies costs more than the scans.
- Keep `findings.md` in the repository and update the status column with
  each commit. At the end, `git log` and `findings.md` tell the same
  story.
- When a fix makes a test pass, check the feature by hand as well.
- Do not let Claude rewrite history or push. Run `git filter-repo` and
  any `git push --force` yourself.

## What you cannot use yet

Deployment (Chapter 30) and CI (Chapter 32) are not needed. Run
everything on your own machine, against `localhost`.
