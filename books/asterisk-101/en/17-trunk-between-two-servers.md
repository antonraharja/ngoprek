# 17. A trunk between two servers

The company opens a branch office with its own Asterisk server. People in
both places should call each other with four digits. The connection
between two phone systems is called a **trunk**. Once you can build one to
your own second server, a trunk to a phone company is only a small step.

## The second server

Make a copy of your virtual machine. Shut it down, right-click it in
VirtualBox and choose **Clone**. Select *Full clone* and *Generate new MAC
addresses for all network adapters*. Start **only the clone** and change:

```bash
sudo hostnamectl set-hostname branch
sudo nano /etc/netplan/50-office.yaml
```

In the file, change the address 192.168.1.12 to 192.168.1.22, save, and
restart:

```bash
sudo reboot
```

Then start the first one again.

| | Main office | Branch |
|---|---|---|
| Name | `pbx` | `branch` |
| Address | 192.168.1.12 | 192.168.1.22 |
| Phones | 101 to 104 | 201 |
| Extensions | 5501 to 5504 | 5601 |

The extensions are the key to a simple solution: 55XX is always the main
office and 56XX is always the branch. Each server knows from the first
two digits where a call has to go.

## The trunk in pjsip.conf

A trunk is an endpoint, like a phone, with one difference: the other side
has a fixed address and does not register. On the main server,
`exercises/17/main/pjsip.d/branch.conf`:

```ini
[branch]
type=endpoint
context=from-branch
disallow=all
allow=g722,ulaw,alaw
direct_media=no
aors=branch

; Where to send calls: a fixed address instead of a registration.
[branch]
type=aor
contact=sip:192.168.1.22:5060
qualify_frequency=60

; Requests from this address belong to the endpoint "branch".
[branch]
type=identify
endpoint=branch
match=192.168.1.22
```

- The **aor** has a `contact`. A phone tells Asterisk its address, here you
  write it down.
- **identify** works in the other direction. When a request arrives from
  192.168.1.22, it belongs to the endpoint `branch`. Without this section,
  Asterisk does not know who is calling and refuses.
- There is no `auth`. The address is the proof. That is acceptable inside
  your own network. Over the internet, use a VPN between the two offices,
  or TLS and a password.
- `context=from-branch`: what calls from the branch may do here.

The file for the branch, `exercises/17/branch/pjsip.d/main.conf`, is the
mirror image: an endpoint `main` with the address 192.168.1.12.

## The trunk in the dialplan

```ini
[to-branch]
exten = _56XX,1,NoOp(Call from ${CALLERID(num)} to the branch: ${EXTEN})
    same = n,Dial(PJSIP/${EXTEN}@branch,30)
    same = n,Hangup()

; Calls that arrive from the branch may only reach our phones.
[from-branch]
include = internal
```

`Dial(PJSIP/5601@branch)` means: call 5601 through the endpoint `branch`.
Compare it with `Dial(PJSIP/101)`, which calls the endpoint itself.

`[from-branch]` includes only `internal`. The branch can call our phones
and nothing more. In particular, it does not include `to-branch`. A call
that comes in from a server must not go back to it. If both sides allowed
that, a call to a wrong number could go back and forth between the servers
until all channels are used.

::: warn
Give incoming trunks their own context, always. If a trunk starts in
`[office]`, everybody on the other side can do everything that your office
can do, including calls that cost money.
:::

The context `to-branch` is included in `[office]` and `[store]`, in
`exercises/17/main/extensions.d/phones.conf`.

## Install it

On the **main server**:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/17/main/pjsip.d/*.conf /etc/asterisk/pjsip.d/
sudo install -o asterisk -g asterisk -m 640 exercises/17/main/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "core reload"
```

On the **branch server**, remove the files of the main office first:

```bash
sudo sh -c 'rm /etc/asterisk/pjsip.d/*.conf /etc/asterisk/extensions.d/*.conf'
nano exercises/17/branch/pjsip.d/phones.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/17/branch/pjsip.d/*.conf /etc/asterisk/pjsip.d/
sudo install -o asterisk -g asterisk -m 640 exercises/17/branch/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "core restart now"
```

`pjsip.conf` and `extensions.conf` came with the clone and stay as they
are. Register one of your devices as 201 at 192.168.1.22.

Check on both sides:

```bash
sudo asterisk -rx "pjsip show contacts"
```

Output:

      Contact:  branch/sip:192.168.1.22:5060       718788686f Avail         0.412

`Avail` means that the other server answers.

## Call

From 101, dial 5601. On the main server:

    -- Executing [5601@office:1] NoOp("PJSIP/101-00000000", "Call from 5501 to the branch: 5601") in new stack
    -- Executing [5601@office:2] Dial("PJSIP/101-00000000", "PJSIP/5601@branch,30") in new stack
    -- Called PJSIP/5601@branch
    -- PJSIP/branch-00000001 answered PJSIP/101-00000000

From 201, dial 5503. Again on the main server:

    -- Executing [5503@from-branch:1] NoOp("PJSIP/branch-00000002", "Internal call from 5601 to 5503") in new stack

The call arrived in `from-branch`. The caller ID is 5601, so the store can
call back.

::: try-this
Switch on `pjsip set logger on` on both servers and call from 101 to
5601. How many `INVITE` requests are sent in total, and between whom?
Phones count too.
:::

## When it does not work

| What you see | What to check |
|---|---|
| The contact is `Unavail` | The address, `ping`, and whether Asterisk runs on the other side. |
| `No matching endpoint found` on the receiving side | `match=` in `identify`. Look at the address in the message. |
| `extension not found in context 'from-main'` | The trunk works. The dialplan of the branch does not contain the number. |
| The call works in one direction only | Each direction needs its own files. Check the side that receives. |

## More on this chapter

One page goes deeper, with more examples and homework:

- [17a One call, two servers](17a-one-call-two-servers.html)

## Homework

::: homework
### Problem 1 — Trace one call

A phone at the branch dials 5502. Write down every context and extension
the call passes, on both servers, until the phone rings.

### Problem 2 — A second branch

Another branch opens at 192.168.1.32 with the extensions 57XX. Write the
files for the main server.
`exercises/17/homework/01-second-branch.conf`.

### Challenge — Branch to branch

Branch 1 (56XX) dials 5701, a phone at branch 2. There is no trunk between
the branches. What has to be added to the main server so that it connects
them? Why does this not create a loop?
:::

Stuck or finished? Open the
[homework solutions page](17-trunk-between-two-servers-solutions.html).
