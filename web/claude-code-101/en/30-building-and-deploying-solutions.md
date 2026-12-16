# 30. Building and deploying — Homework solutions

The solution files are in `exercises/30/homework/solutions/`.

## Problem 1 — The client address

**Problem.** Make `ClientIP` use `X-Forwarded-For`, but only when it is
safe.

**How to think about it.** Two questions decide what the function may
believe:

1. Who opened the TCP connection? `r.RemoteAddr` cannot be forged: it is
   the other end of the connection. If that is not one of your proxies,
   the request came straight from a client, and any header in it was
   written by that client.
2. Which part of the header did your proxy write? A proxy *appends* the
   address it received the connection from. Everything to the left of
   that came from the client, or from proxies you do not control. Only
   the last entry was written by your proxy.

Before the change, `go test` prints, among other lines:

    --- FAIL: TestClientIP (0.00s)
        --- FAIL: TestClientIP/through_the_proxy (0.00s)
            clientip_test.go:36: got "127.0.0.1", want "203.0.113.9"
        --- FAIL: TestClientIP/through_the_proxy,_a_list (0.00s)
            clientip_test.go:36: got "127.0.0.1", want "203.0.113.9"
        --- FAIL: TestClientIP/through_the_proxy,_two_header_lines (0.00s)
            clientip_test.go:36: got "127.0.0.1", want "203.0.113.9"
        --- FAIL: TestClientIP/IPv6_proxy (0.00s)
            clientip_test.go:36: got "::1", want "2001:db8::5"
    FAIL

**Worked solution.**
`exercises/30/homework/solutions/clientip/clientip.go`:

```go
func ClientIP(r *http.Request, trusted []netip.Prefix) string {
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	if err != nil {
		return r.RemoteAddr
	}
	remote, err := netip.ParseAddr(host)
	if err != nil || !isTrusted(remote, trusted) {
		return host
	}

	values := r.Header.Values("X-Forwarded-For")
	if len(values) == 0 {
		return host
	}
	parts := strings.Split(values[len(values)-1], ",")
	last := strings.TrimSpace(parts[len(parts)-1])
	addr, err := netip.ParseAddr(last)
	if err != nil {
		return host
	}
	return addr.String()
}
```

`isTrusted` checks the address against each prefix with
`netip.Prefix.Contains`, after `Unmap`, so an IPv4 address written in
IPv6 form still matches an IPv4 prefix. The header can arrive as one line
with commas or as several lines; the last line, last entry is the right
one in both cases. A value that does not parse as an address falls back
to the connection address and is never written into a log as it is.

    ok  	example.com/clientip	0.002s

**Why the last address and not the first.** Many examples on the web
take the first entry, "the original client". That entry is whatever the
client sent. With the first entry, an attacker sends
`X-Forwarded-For: 192.0.2.1`, then `192.0.2.2`, and so on, and gets a
fresh login limit for every request. Caddy, as tested in the chapter,
replaces the header of an untrusted client, but a different proxy, or
Caddy with other settings, appends to it. Taking the last entry is
correct in both cases.

**Common mistakes.**

- Trusting the header when `trusted` is empty. Empty must mean "trust
  nobody", which is the current behaviour.
- Comparing `RemoteAddr` with the string `"127.0.0.1"`. That misses
  `::1` and does not work for a proxy on another machine.
- Editing the test so it passes. The test is the specification here.

## Problem 2 — Review a unit file

**Problem.** Find the problems in `02-review-this.service`.

**Worked solution.** Line by line:

| Line | Problem | Consequence |
|---|---|---|
| no `User=` | Runs as root | A bug that lets an attacker write a file or run a command does it as root |
| `-addr :4000` | Listens on every interface | Anyone can reach the app on port 4000 directly: plain HTTP, no Caddy, forged `X-Forwarded-For` |
| `-db /usr/local/bin/snipbox.db` | Data next to the binary | With `ProtectSystem=strict` the directory is read-only and the service fails at start. Without it, the binary's directory must be writable by the service |
| no `-secure-cookies` | Cookie also sent over HTTP | A session cookie can leak on a plain HTTP request |
| `Restart=always` without `RestartSec` | Restarts even after a clean stop, at the default interval | A service that fails at start restarts over and over until systemd's start limit stops it; the journal fills with the same error |
| `Environment=SNIPBOX_ADMIN_PASSWORD=...` | A secret in the unit | Snipbox does not read it at all. Secrets in `Environment=` are visible to anyone who can run `systemctl show snipbox`, and the unit file is often in version control |
| no `UMask`, no `StateDirectory` | Default file modes | The database is readable by every user on the machine |

The corrected unit is
`exercises/30/homework/solutions/02-review-this.service`. It is the
chapter's unit with fewer hardening lines; both are correct.

**Common mistakes.** Fixing the address and missing the secret. A line
that does nothing still leaks the value it holds.

## Problem 3 — A backup schedule

**Worked solution.** Two files in `exercises/30/homework/solutions/`:

`snipbox-backup.service` runs the script once (`Type=oneshot`) as the
`snipbox` user. The service has `ProtectSystem=strict`, so the backup
directory must be named in `ReadWritePaths=`. It also has to exist and
belong to `snipbox`:

```bash
sudo install -d -o snipbox -g snipbox -m 0700 /var/backups/snipbox
sudo install -m 0755 deploy/backup.sh /usr/local/bin/snipbox-backup.sh
```

`snipbox-backup.timer`:

```text
[Timer]
OnCalendar=*-*-* 03:00:00
Persistent=true
```

`Persistent=true` runs a missed backup at the next boot if the server
was off at 03:00. Checks:

```bash
systemd-analyze verify snipbox-backup.service snipbox-backup.timer
systemd-analyze calendar "*-*-* 03:00:00"
```

Output:

    snipbox-backup.service: Command /usr/local/bin/snipbox-backup.sh is not executable: No such file or directory
    Normalized form: *-*-* 03:00:00
        Next elapse: Thu 2026-12-17 03:00:00 WIB
           (in UTC): Wed 2026-12-16 20:00:00 UTC
           From now: 14h left

The only complaint is the script that is not installed on the test
machine. The time is the server's local time zone: check it with
`timedatectl` before you rely on "03:00".

**Common mistakes.** Old backups are never deleted and fill the disk.
Add a cleanup step, for example `find /var/backups/snipbox -name
'snipbox-*.db' -mtime +30 -delete`, after you have decided how many days
to keep. That number is your decision, not Claude's.

## Challenge — Trusted proxies in Snipbox

There is no reference code for this one; what matters is how you check
the result. A good diff:

- Adds `-trusted-proxy` with an empty default, parses it once at start
  with `netip.ParsePrefix` for each comma-separated value, and exits with
  an error that names the bad value.
- Stores the prefixes in `app` and passes them to `ClientIP`. Every call
  of `clientIP` changes, including the security log lines.
- Has a handler test with two clients behind a trusted proxy (same
  `RemoteAddr`, different `X-Forwarded-For`) that get separate login
  limits, and one where a direct client's forged header is ignored.
- Updates `deploy/snipbox.service` with `-trusted-proxy 127.0.0.1/32` and
  the `[Unreleased]` section of `changelog.md`.

If Claude's version gives the flag a default such as `127.0.0.1/32`, ask
it to remove the default: a default that trusts a proxy is a security
decision made for the user without asking.
