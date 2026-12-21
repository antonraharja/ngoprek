# 06. Hello, Friend

In this chapter a phone makes its first call. You create one account,
write a dialplan with one extension, connect a phone, and dial 1000. The
server answers and says "Hello, world".

## The account

`exercises/06/pjsip.conf` contains one phone account:

```ini
[transport-udp]
type=transport
protocol=udp
bind=0.0.0.0:5060

; Account 101 is made of three sections with the same name.

; 1. The endpoint: how Asterisk talks to the phone, and where its calls go.
[101]
type=endpoint
context=office
disallow=all
allow=g722,ulaw,alaw
auth=101
aors=101
callerid="Front Desk" <101>

; 2. The auth: the username and password the phone must send.
[101]
type=auth
auth_type=userpass
username=101
password=CHANGE-ME-101

; 3. The aor (address of record): where the phone is right now.
[101]
type=aor
max_contacts=1
remove_existing=yes
qualify_frequency=60
```

The first section opens port 5060 for SIP. `0.0.0.0` means: on every
address of this server.

After that, one account takes three sections. They have the same name,
101, and a different `type`:

- **endpoint**: how Asterisk talks to this phone.
    - `context=office`: calls from this phone start in the part of the
      dialplan called `office`.
    - `disallow=all`, then `allow=g722,ulaw,alaw`: the codecs. First
      forbid everything, then allow three. G.722 sounds better than a
      normal phone line. The other two are understood by every device.
    - `auth` and `aors` name the other two sections.
    - `callerid`: the name and number other phones see.
- **auth**: the username and the password.
- **aor**, *address of record*: where the phone can be reached.
    - `max_contacts=1`: one device at a time.
    - `remove_existing=yes`: a new device replaces the old one.
    - `qualify_frequency=60`: ask the phone every 60 seconds whether it is
      still there.

## The dialplan

`exercises/06/extensions.conf`:

```ini
[general]
static=yes
writeprotect=no
clearglobalvars=no

[office]
exten = 1000,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,Hangup()
```

Ignore `[general]` for now. `[office]` is the context from the account.
Inside it, the extension `1000` has four steps: answer the call, wait a
second, play a sound file, hang up. Chapter 9 explains every word of it.

## Copy the files to their place

Choose a password first. Open the file in your home directory and replace
`CHANGE-ME-101`:

```bash
nano exercises/06/pjsip.conf
```

::: warn
Never use a short password or one like `101` for a phone account.
Programs on the internet try such passwords on every SIP server they
find, and whoever gets in can make calls at your expense. Let the
computer choose one: `openssl rand -base64 18`.
:::

Every password in this book's files starts with `CHANGE-ME`. That way you
can find the ones you forgot with one command:

```bash
sudo grep -rn CHANGE-ME /etc/asterisk
```

Now install both files and restart Asterisk. A restart is the
safe choice when ports and transports change:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/06/*.conf /etc/asterisk/
sudo asterisk -rx "core restart now"
```

Check that the account exists:

```bash
sudo asterisk -rx "pjsip show endpoints"
```

Below a long header, it says:

     Endpoint:  101/101                                  Unavailable   0 of inf
         InAuth:  101/101
            Aor:  101                                    1

`Unavailable` is correct: no phone is connected yet.

## Connect a phone

You need a program or a device that speaks SIP. This book uses
**Linphone**, which is open source and exists for Windows, macOS, Linux,
Android and iOS. Get it from <https://www.linphone.org> or from the app
store of your phone. Any other SIP phone works too.

In Linphone, choose to log in with a **third-party SIP account**, not a
Linphone account, and enter:

| Field | Value |
|---|---|
| Username | `101` |
| Password | the password you chose |
| Domain | `192.168.1.12` |
| Transport | UDP |

A desk phone has the same fields on its settings page in the browser.
*Domain* is sometimes called *server*, *registrar* or *proxy*.

::: note
A mobile phone must use the Wi-Fi of your network, not mobile data.
192.168.1.12 is a private address that does not exist outside.
:::

The phone should say that it is connected or registered. Ask the server:

```bash
sudo asterisk -rx "pjsip show contacts"
```

Output:

      Contact:  101/sip:101@192.168.1.101:5060     0cd72af27e Avail         0.550

Asterisk now knows where 101 is. `Avail` means it answered, 0.550 is the
time that took in milliseconds.

## The first call

Open the Asterisk console, so that you can see what happens:

```bash
sudo asterisk -rvvv
```

Dial **1000** on the phone. You hear "Hello, world", and the console
shows every step:

    -- Executing [1000@office:1] Answer("PJSIP/101-00000000", "") in new stack
    -- Executing [1000@office:2] Wait("PJSIP/101-00000000", "1") in new stack
    -- Executing [1000@office:3] Playback("PJSIP/101-00000000", "hello-world") in new stack
    -- <PJSIP/101-00000000> Playing 'hello-world.gsm' (language 'en')
    -- Executing [1000@office:4] Hangup("PJSIP/101-00000000", "") in new stack
      == Spawn extension (office, 1000, 4) exited non-zero on 'PJSIP/101-00000000'

`[1000@office:3]` reads: extension 1000, context `office`, step 3.
`PJSIP/101-00000000` is the channel, the leg between Asterisk and phone
101. The last line looks like an error, but is not. It is how Asterisk
says that the call ended.

Type `exit` to leave the console. Asterisk keeps running.

## When it does not work

| What you see | What to check |
|---|---|
| The phone says that it cannot connect, the console shows nothing | Is the phone in the same network? Does `ping 192.168.1.12` work from another device there? |
| `No matching endpoint found` | The username on the phone, and whether `pjsip show endpoints` lists 101. |
| `Failed to authenticate` | The password. |
| `pjsip show endpoints` finds no objects | An error in `pjsip.conf`. Read the end of `/var/log/asterisk/messages.log`. |
| `rejected because extension not found in context 'office'` | Was `extensions.conf` copied? Does `dialplan show office` list 1000? |
| The call connects and there is no sound | The volume of the phone. In a home network this is rarely Asterisk. Otherwise, Chapter 16. |

With an unknown username, `Failed to authenticate` appears as well, after
`No matching endpoint found`. So if `No matching endpoint found` appears at
all, look at the username. If only `Failed to authenticate` appears, the
password is wrong.

## More on this chapter

One page changes the account line by line and shows what happens:

- [06a An account, setting by setting](06a-account-settings.html)

## Homework

::: homework
### Problem 1 — Break it on purpose

Make these mistakes one at a time, and write down the message in the
console for each. Undo each one before you make the next.

1. Type a wrong password on the phone.
2. Type the username `110` on the phone.
3. Dial 1005.

### Problem 2 — Make 1000 say three things

Change extension 1000 so that it plays `hello-world`, waits one second,
then plays `demo-thanks` and `vm-goodbye`. The starter file is
`exercises/06/homework/01-two-prompts.conf`.

### Challenge — Choose your own sound

List the sound files with `ls /usr/share/asterisk/sounds/en | less`. Find
one you like and let 1000 play it. How do you write the name of a file in
a subdirectory, such as `digits`?
:::

Stuck or finished? Open the
[homework solutions page](06-hello-friend-solutions.html).
