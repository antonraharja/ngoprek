# 14. Permissions and settings — Homework solutions

The solution files are in `exercises/14/homework/solutions/`.

## Problem 1 — Read the rules

**How to think about it.** Read each rule as "what could happen without
anyone being asked?" Then look at the rules together: two harmless
rules can combine into a harmful one.

**Worked solution.** The file `exercises/14/homework/01-settings.json`:

- `defaultMode: acceptEdits`: file edits in the project run without a
  prompt. Reasonable under git.
- Allows `Bash`: **every** shell command, without a prompt. This makes
  `Bash(go test *)` pointless, and makes the deny rule below the only
  check on the shell.
- Allows `WebFetch`: fetches from any domain.
- Allows `Read(~/.aws/**)`: reading your AWS credentials.
- Denies `Bash(rm -rf *)`: only that spelling. `rm -r -f`, `rm -fr`,
  `find . -delete` and a script that deletes are all still allowed,
  because `Bash` is.
- Denies `Read(./.env)`.

The two rules not to accept: `Bash` and `Read(~/.aws/**)`. Either is a
problem; together with `WebFetch` and unrestricted `Bash`, they give a
path to read cloud credentials and send them out with no prompt at all.
An instruction injected into a file the session reads would need nothing
else ([Chapter 14](14-permissions-and-settings.html), prompt injection).

**Common mistakes.**

- Counting `Bash(rm -rf *)` in the deny list as protection. A deny list
  of dangerous spellings cannot be complete. Keep the allow list narrow
  instead.

## Problem 2 — Will it prompt?

**Worked solution.**

| # | Action | Result | Rule |
|---|---|---|---|
| 1 | `go test ./...` | Runs | `Bash(go test *)` |
| 2 | `go test -race -run TestHome ./...` | Runs | `Bash(go test *)` |
| 3 | `go vet ./...` | Runs | `Bash(go vet *)` |
| 4 | `git status` | Runs | `Bash(git status)` |
| 5 | `git status --short` | Prompts | Only the exact `git status` is allowed |
| 6 | `git commit -m "Add search"` | Prompts | `ask` rule |
| 7 | `git push origin main` | Refused | `Bash(git push *)` |
| 8 | `git push` | Refused | `Bash(git push)` |
| 9 | `sqlite3 snipbox.db ...` | Prompts | No rule for `sqlite3`. `Read(./**/*.db)` is a rule for the Read tool, not for shell commands |
| 10 | Read `.env.local` | Refused | `Read(./.env.*)` |
| 11 | Edit `handlers.go` | Prompts | `default` mode asks before edits |
| 12 | `go mod tidy` | Runs | `Bash(go mod tidy)` |
| 13 | `go get golang.org/x/crypto` | Prompts | Not allowed; adding a dependency should be a decision |

**Common mistakes.**

- Number 5: assuming `Bash(git status)` covers flags. If you want that,
  add `Bash(git status *)`.
- Number 9: assuming the `.db` deny rule blocks `sqlite3`. It does not;
  it blocks the Read tool. The prompt is your chance to decide.

## Problem 3 — Write the rules

**Worked solution.** `exercises/14/homework/solutions/03-settings.json`:

```json
{
  "permissions": {
    "allow": [
      "Bash(npm test)",
      "Bash(npm run lint)"
    ],
    "ask": [
      "Bash(npm install)",
      "Bash(npm install *)"
    ],
    "deny": [
      "Read(./config/production.json)",
      "Edit(./config/production.json)",
      "Bash(npm publish)",
      "Bash(npm publish *)"
    ]
  }
}
```

Each command appears twice where it can be run with or without
arguments. The deny for `Edit` is not in the task, but a file Claude
must not read is usually a file it must not overwrite either.

**Common mistakes.**

- Only `Bash(npm install *)`: plain `npm install` would then fall back
  to the default behaviour. In `default` mode that also prompts, but in
  a more permissive mode it might not. The `ask` rule makes it explicit.
- A trailing comma after the last item. JSON does not allow it, and
  `python3 -m json.tool` reports it.

## Challenge — Where did that rule come from?

Typical result: most allow rules are in `.claude/settings.local.json`,
written by "do not ask again", and many are more specific than needed
(`Bash(go test -run TestHome ./...)`) or broader than intended
(`Bash(curl *)`). Replace the specific ones with one pattern in the
shared `.claude/settings.json` if the team agrees, and remove the broad
ones.
