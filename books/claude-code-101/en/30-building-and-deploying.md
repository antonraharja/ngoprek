# 30. Building and deploying

At the end of Part 6, Snipbox passes its tests and its security review.
It has only run on your own computer so far. This chapter turns it into
one file you can copy to a server, runs it there as a service behind an
HTTPS proxy, and sets up backups that you have tested by restoring one.

Claude writes most of the deployment files in this chapter. Deployment
files need closer review than application code, because a wrong line in
them can expose the whole server and no test catches it. This chapter
goes through each file line by line.

The code is in `projects/06-snipbox-release/finished/`. It is v3 from
[the Part 6 project](project-05-snipbox-audit.html) plus a `-version`
flag, and the `deploy/` folder written in this chapter.

## One binary

Go compiles a program and everything it uses into one executable file.
Snipbox also embeds its templates and its stylesheet with `embed`, so
the binary is the whole app:

```bash
go build -o snipbox .
stat -c '%s %n' snipbox
./snipbox -version
```

Output (`stat -c` is the Linux form; on macOS use `ls -l`):

    19101928 snipbox
    dev

About 19 MB, with no other file needed at run time: no template folder,
no shared library, no Go installation on the server. The database file
is created on first start.

The version says `dev`. It comes from a variable in `main.go`:

```go
// version is set at build time: go build -ldflags "-X main.version=1.0.0"
var version = "dev"
```

## Setting the version at build time

The linker can overwrite a string variable while it builds. The `-X`
flag takes the full name of the variable, `main.version`, and the new
value:

```bash
go build -ldflags "-X main.version=1.0.0" -o snipbox .
./snipbox -version
```

Output:

    1.0.0

Snipbox also logs the version when it starts, so a log line tells you
which build was running when something happened:

    {"time":"2026-12-16T12:04:02.324006942+07:00","level":"INFO","msg":"listening","addr":"localhost:4701","version":"1.0.0"}

Go records more about a build in the binary. `go version -m` prints it:

```bash
go version -m snipbox
```

Part of the output:

    snipbox: go1.26.8
    	path	example.com/snipbox
    	mod	example.com/snipbox	v0.0.0-20261216050101-fff16ff2dc77+dirty
    	dep	golang.org/x/crypto	v0.62.0	h1:fnfBGeDTM7ALeYoo88VbAksoKfWscObCOiUvImAbwZo=
    	dep	modernc.org/sqlite	v1.64.0	h1:xCoLcRc2g33gLkmaRrcsJLitr4TRMQGGb3H4HYs3mbM=

The Go version, every dependency with its checksum, and a version for
the module itself. `+dirty` means the working tree had changes that were
not committed when the binary was built. Here the change was the binary
itself: `snipbox` was not in `.gitignore`, so Git saw an untracked file.
After adding the build output to `.gitignore`, committing, and tagging
the commit `v1.0.0` ([Chapter 31](31-versions-and-releases.html) covers
tags), the same command prints:

    	mod	example.com/snipbox	v1.0.0
    	build	vcs=git
    	build	vcs.revision=b6dfbd6d67b5018c4531d74edbf6e166cfa4107d
    	build	vcs.time=2026-12-16T05:01:28Z
    	build	vcs.modified=false

A release binary should always show `vcs.modified=false`. Otherwise
nobody can say which source it was built from.

## Building for another system

Your laptop and your server may differ. Go cross-compiles: set `GOOS`
and `GOARCH`, and it builds for that system without any extra tools.

```bash
CGO_ENABLED=0 GOOS=linux GOARCH=arm64 go build -ldflags "-X main.version=1.0.0" -o snipbox-linux-arm64 .
CGO_ENABLED=0 GOOS=windows GOARCH=amd64 go build -o snipbox.exe .
file snipbox-linux-arm64 snipbox.exe
```

Output (shortened):

    snipbox-linux-arm64: ELF 64-bit LSB executable, ARM aarch64, version 1 (SYSV), statically linked, ...
    snipbox.exe: PE32+ executable for MS Windows 6.01 (console), x86-64, 16 sections

`CGO_ENABLED=0` turns off calls into C code. Many SQLite drivers for Go
wrap the C library and need a C compiler for the target system.
Snipbox uses `modernc.org/sqlite`, a translation of SQLite into Go, so it
builds with cgo turned off and the result is statically linked: it runs
on any Linux of that architecture.

::: note
`go test -race` is the exception. The race detector needs cgo and a C
compiler on the machine that runs the tests. That is your computer and
the CI runner ([Chapter 32](32-claude-on-github.html)), not the server.
:::

## Where it will run

The setup in this chapter is common for a small app:

- A Linux server with systemd (any current Debian or Ubuntu).
- Snipbox runs as a systemd service under its own user, listening only
  on `127.0.0.1:4000`. Nothing outside the server can reach it directly.
- Caddy listens on ports 80 and 443, gets a certificate for your domain,
  and forwards requests to Snipbox.

```text
browser --HTTPS--> Caddy :443 --HTTP--> Snipbox 127.0.0.1:4000 --> /var/lib/snipbox/snipbox.db
```

::: note
The files in this chapter were checked with `systemd-analyze verify` and
`caddy validate`. Caddy and Snipbox were run together on one machine for
the proxy test below. They were not installed on a public server for
this book, so the steps that need a domain and a certificate were not
run.
:::

## Asking Claude for the deployment files

Start a session in the Snipbox repository on a new branch, and give
Claude everything it needs to know. Do not leave choices open that
matter: the user, the address, the paths, the HTTPS setting. Prompt 1 in
`exercises/30/prompts.txt`:

```text
Write the deployment files for Snipbox in a new deploy/ folder:

- deploy/snipbox.service: a systemd unit. The binary is
  /usr/local/bin/snipbox. It runs as a dedicated system user "snipbox",
  listens on 127.0.0.1:4000 only, keeps its database in
  /var/lib/snipbox/snipbox.db (use StateDirectory), and passes
  -secure-cookies because Caddy serves HTTPS in front of it. Files it
  creates must be readable by the service user only. Add the systemd
  hardening options that do not break a Go binary that writes only to its
  state directory, and comment why each group is there.
- deploy/Caddyfile: Caddy as an HTTPS reverse proxy for
  snipbox.example.com to 127.0.0.1:4000, with compression and HSTS.
- deploy/backup.sh: an online backup with sqlite3 .backup. It takes the
  database path and the backup directory as required arguments (no
  defaults), writes a time-stamped file readable by the owner only, runs
  PRAGMA integrity_check on the copy, and prints the path.

Do not change any Go code. When you are done, list every value you chose
that I did not give you.
```

The last line is the important one. Every value Claude picked by itself
is a value you have to check. The result is in
`projects/06-snipbox-release/finished/deploy/`.

## Reviewing the unit file

Open `projects/06-snipbox-release/finished/deploy/snipbox.service`.
Read it as if a new colleague had written it.

| Line | What to check |
|---|---|
| `User=snipbox`, `Group=snipbox` | Not root. A bug in the app then gives an attacker the rights of an account that owns nothing but the database |
| `ExecStart=... -addr 127.0.0.1:4000` | Loopback only. `-addr :4000` would listen on every interface, so anyone could skip Caddy and HTTPS |
| `-db /var/lib/snipbox/snipbox.db` | Inside the state directory, the only place the service may write |
| `-secure-cookies` | The session cookie is sent only over HTTPS. Without it a cookie can leak over plain HTTP |
| `Restart=on-failure` | Restarts after a crash, not after a clean stop |
| `StateDirectory=snipbox`, `StateDirectoryMode=0700` | systemd creates `/var/lib/snipbox`, owned by the service user, closed to others |
| `UMask=0077` | New files (the database, its `-wal` and `-shm` files) get mode 0600 |
| `ProtectSystem=strict` | The whole file system is read-only for the service, except the state directory |
| `ProtectHome`, `PrivateTmp`, `PrivateDevices`, `NoNewPrivileges`, ... | Hide home directories, give a private `/tmp`, no devices, no way to gain rights |
| `MemoryDenyWriteExecute=true` | Fine for Go: the runtime does not generate code at run time |

`UMask` is easy to skip, and it matters. Without it, the process gets
the default umask, usually 022. Snipbox was started from a shell with
that umask, one account was registered, and
`stat -c '%A %s %n' data/*` printed the mode, the size and the name of
each file:

    -rw-r--r-- 4096 data/snipbox.db
    -rw-r--r-- 32768 data/snipbox.db-shm
    -rw-r--r-- 65952 data/snipbox.db-wal

Every user on the machine could read the database, including the
password hashes. Also notice the sizes: the new data is in the `-wal`
file, not in `snipbox.db` yet. Copying only `snipbox.db` would miss it,
which is why the backup below uses SQLite's own backup command.

`systemd-analyze verify` checks the syntax and the option names:

```bash
systemd-analyze verify deploy/snipbox.service
```

Output on a machine where Snipbox is not installed:

    snipbox.service: Command /usr/local/bin/snipbox is not executable: No such file or directory

The only complaint is the missing binary. A misspelled option would be
reported here too.

::: try-this
Ask Claude prompt 2 from `exercises/30/prompts.txt`: what happens if
`UMask=0077` is removed? Then check its answer against the `stat`
output above.
:::

### Mistakes to look for

These are typical in deployment files written by anyone, Claude
included:

- Listening on all interfaces (`:4000` or `0.0.0.0:4000`).
- No `User=`, so the service runs as root.
- The database next to the binary in `/usr/local/bin`. With
  `ProtectSystem=strict` that directory is read-only and the service
  fails at start. Without it, the binary's directory becomes writable
  data.
- A secret in `Environment=`. Anyone who can run `systemctl show` on the
  server can read it. Snipbox needs no secret, so there should be none.
- `Restart=always` without `RestartSec`, which restarts a broken service
  in a tight loop.

## Caddy in front

`deploy/Caddyfile`:

```text
snipbox.example.com {
	encode zstd gzip
	header Strict-Transport-Security "max-age=31536000"
	reverse_proxy 127.0.0.1:4000
	log
}
```

Caddy gets a certificate for the domain from a public certificate
authority and renews it. For that, the domain must point to the server
and ports 80 and 443 must be open. HTTP requests are redirected to
HTTPS. `Strict-Transport-Security` tells browsers to use only HTTPS for
this domain for a year: add it after HTTPS works, because a browser that
has seen it will refuse plain HTTP.

```bash
caddy validate --adapter caddyfile --config deploy/Caddyfile
```

The last line of the output:

    Valid configuration

## The client address behind the proxy

Snipbox limits login attempts per client address, and it writes the
address into every security event. `clientIP` in `middleware.go` takes
it from the TCP connection:

```go
func clientIP(r *http.Request) string {
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	...
```

Behind Caddy, the TCP connection comes from Caddy, which runs on the same
machine. Every request then has the address `127.0.0.1`.

To see the effect, Snipbox and Caddy were started locally, with Caddy on
port 4705 forwarding to Snipbox on 4704. On Linux, `curl --interface`
can send from different loopback addresses, which plays two clients:
`127.0.0.2` is the attacker and `127.0.0.3` is a user. Directly to
Snipbox first, six wrong passwords from the attacker, then one from the
user:

    direct:
    401 401 401 401 401 429
    other client: 401

The attacker is limited after five attempts. The user is not affected.
The same through Caddy:

    via caddy:
    401 401 401 401 401 429
    other client: 429

The user is locked out too, because Snipbox sees both as `127.0.0.1`.
One person with a script can keep the login page closed for everyone.
The security log is no help either:

    {"time":"...","level":"WARN","msg":"security","event":"login_failed","user":"ana","ip":"127.0.0.1"}
    {"time":"...","level":"WARN","msg":"security","event":"login_rate_limited","ip":"127.0.0.1"}

Caddy passes the real address in the `X-Forwarded-For` header. A small
test server that prints the header showed what arrives through Caddy,
even when the client sends a forged header of its own:

    RemoteAddr=127.0.0.1:50504 X-Forwarded-For=["127.0.0.2"]

And what arrives when the client connects to the app directly:

    RemoteAddr=127.0.0.2:44682 X-Forwarded-For=["203.0.113.9"]

So the header can be trusted only when the connection comes from your
proxy. Reading `X-Forwarded-For` on every request would let any client
that reaches the app directly pick its own address, and with it get
unlimited login attempts. That would be worse than the current code.

The correct fix: a list of trusted proxy networks, given in
configuration; the header is used only for connections from those
networks, and then only its last entry, the one your proxy wrote.
That is Problem 1 and the Challenge in this chapter's homework.

Snipbox 1.0.0 is released without this fix. The changelog lists it
under "Known issues", so whoever deploys it knows. A known limit that
is written down is acceptable in a release. The same limit that nobody
noticed is a bug.

::: try-this
Ask Claude prompt 3 from `exercises/30/prompts.txt`. Check whether the
two fixes it proposes include "always trust `X-Forwarded-For`". If one
does, ask what a client that connects directly can do with it.
:::

## Backups and a restore test

SQLite keeps the database in one file plus the `-wal` file while it
runs. `cp` on a live database can copy a half-written state. The
`.backup` command of the `sqlite3` tool copies a consistent snapshot
while the server keeps running. `deploy/backup.sh` wraps it:

```bash
deploy/backup.sh data/snipbox.db backups
```

Output:

    backups/snipbox-20261216T050402Z.db

The script ran `PRAGMA integrity_check` on the copy before it printed
the path. Its arguments are required; without them it stops:

    usage: backup.sh DATABASE BACKUP_DIR

A backup that has never been restored is a hope, not a backup. The
restore test: start a second Snipbox on another port with a copy of the
backup, and check that the data is there.

```bash
cp backups/snipbox-20261216T050402Z.db restore/snipbox.db
./snipbox -addr localhost:4702 -db restore/snipbox.db &
curl -s localhost:4702/healthz
curl -s localhost:4702/ | grep -o 'Backup test'
kill %1
```

Output:

    ok
    Backup test

`Backup test` is the title of the snippet that was created before the
backup. Run this test on a schedule, not only once: Problem 3 adds a
systemd timer for the backup itself.

Keep copies off the server too. A backup on the same disk is lost with
the disk.

## Installing and updating

On the server, once:

```bash
sudo useradd --system --no-create-home --shell /usr/sbin/nologin snipbox
sudo install -m 0755 snipbox /usr/local/bin/snipbox
sudo install -m 0644 deploy/snipbox.service /etc/systemd/system/snipbox.service
sudo systemctl daemon-reload
sudo systemctl enable --now snipbox
journalctl -u snipbox -n 20
```

To update, copy the new binary and restart:

```bash
sudo install -m 0755 snipbox /usr/local/bin/snipbox
sudo systemctl restart snipbox
```

On `restart`, systemd sends `SIGTERM`. Snipbox shuts down gracefully, as
set up in [Chapter 25](25-stability-scan.html): it stops accepting new
connections and finishes the requests in progress, for up to 10 seconds.

Claude can write these commands for you. Do not let it run them against
a production server from your laptop session. Run them yourself, and
read each one first.

## Homework

Homework files are in `exercises/30/homework/`, and the prompts in
`exercises/30/homework/prompts.txt`.

::: homework
### Problem 1 — The client address

`exercises/30/homework/clientip/` is a small Go module with the
`ClientIP` function as Snipbox 1.0.0 has it, and a table test of the
behaviour it should have. Run `go test` there: four cases fail. With
Claude or without, change only `clientip.go` until all pass. Then read
your version and explain why it takes the **last** address in the header
and not the first.

### Problem 2 — Review a unit file

`exercises/30/homework/02-review-this.service` was written in a hurry.
List every problem in it, with what an attacker or a failure could do,
then write a corrected version.

### Problem 3 — A backup schedule

Write a systemd service and timer that run `backup.sh` every night at
03:00, as the `snipbox` user, into `/var/backups/snipbox`. Check both
with `systemd-analyze verify`, and the time with
`systemd-analyze calendar`.

### Challenge — Trusted proxies in Snipbox

Add a `-trusted-proxy` flag to Snipbox that uses your `ClientIP`. It has
no default value. Prompt: "Challenge" in
`exercises/30/homework/prompts.txt`. Review the diff with the questions
from [Chapter 20](20-reviewing-code.html).
:::

Stuck or finished? Open the
[homework solutions page](30-building-and-deploying-solutions.html).
