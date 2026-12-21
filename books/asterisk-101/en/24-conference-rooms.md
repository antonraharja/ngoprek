# 24. Conference rooms

In a conference room, any number of people talk to each other. Everybody
dials the same number. The application is called **ConfBridge**.

::: note
Old instructions use `MeetMe`. It needed the DAHDI driver and is no longer
in the Ubuntu package. Everything it did, ConfBridge does as well.
:::

## Open rooms

    exten = _61XX,1,Answer()
        same = n,ConfBridge(${EXTEN},small-room,open-user,guest-menu)
        same = n,Hangup()

6105 is room 5. A room exists as soon as somebody enters and disappears
when the last person leaves. You do not have to create it.

The four arguments are the name of the room and three **profiles**:

| Argument | Profile | Decides |
|---|---|---|
| `small-room` | bridge | about the room: how many people, recording |
| `open-user` | user | about one person: PIN, announcements, rights |
| `guest-menu` | menu | which keys work during the conference |

The profiles are in `exercises/24/confbridge.conf`:

```ini
[small-room]
type=bridge
max_members=10
mixing_interval=20

; ---- User profiles: settings for one person in a room ----

; Anyone in an open room. Music plays while they are alone.
[open-user]
type=user
music_on_hold_when_empty=yes
announce_user_count=yes
```

While you are alone, you hear music. When somebody enters, a sound is
played, and they are told how many people are there.

## A meeting room with a host

For meetings with people from outside, a room should have a PIN and
somebody who is in charge. Both dial into the same room, `meeting`, with
different profiles:

```ini
[services]
; 6000: the meeting room, for guests. 6001: the same room, for the host.
exten = 6000,1,Answer()
    same = n,ConfBridge(meeting,small-room,guest,guest-menu)
    same = n,Hangup()

exten = 6001,1,Answer()
    same = n,ConfBridge(meeting,small-room,host,host-menu)
    same = n,Hangup()
```

```ini
[guest]
type=user
pin=CHANGE-ME-guest
wait_marked=yes
end_marked=yes
music_on_hold_when_empty=yes

; The host: the meeting starts when they join and ends when they leave.
[host]
type=user
pin=CHANGE-ME-host
admin=yes
marked=yes
```

- The host is a **marked** user (`marked=yes`).
- `wait_marked=yes`: guests hear music until a marked user arrives.
- `end_marked=yes`: when the last marked user leaves, the guests are
  disconnected. Nobody keeps using the room by accident.
- `admin=yes`: the host can lock the room and remove people.

Keys during the conference:

| Key | Guest | Host |
|---|---|---|
| 1 | microphone off and on | microphone off and on |
| 2 | | lock the room |
| 3 | | remove the person who came last |
| 4, 6 | quieter, louder | quieter, louder |

## Install it

Choose two different PINs, digits only:

```bash
nano exercises/24/confbridge.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/24/confbridge.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/24/extensions.d/conference.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "module reload app_confbridge.so"
sudo asterisk -rx "dialplan reload"
```

Call 6105 from two phones, and look at the room:

```bash
sudo asterisk -rx "confbridge list"
```

Output:

    Conference Bridge Name           Users  Marked Locked Muted
    ================================ ====== ====== ====== =====
    6105                                  2      0 No     No

`confbridge list 6105` shows the people. `confbridge kick 6105 all` ends
the conference from the console.

::: try-this
Enter 6000 as a guest with the first phone. Then enter 6001 as the host
with the second one. What does the guest hear at the moment the host
arrives? Hang up the host. What happens to the guest?
:::

## A meeting, seen from the console

102 dials 6000 and enters the PIN. The host is not there yet:

```bash
sudo asterisk -rx "confbridge list meeting"
```

Output:

    Channel                        Flags  User Profile     Bridge Profile   Menu             CallerID
    ============================== ====== ================ ================ ================ ================
    PJSIP/102-00000043             WEw    guest            small-room       guest-menu       5502

The letters under `Flags` show the state of each person:

| Letter | Meaning |
|---|---|
| `W` | must wait for a marked user |
| `w` | is waiting right now |
| `E` | is disconnected when the last marked user leaves |
| `M` | is a marked user |
| `A` | is an administrator |
| `m` | has the microphone off |

Then 101 dials 6001. The `w` disappears, and the meeting begins:

    PJSIP/101-00000044             AM     host             small-room       host-menu        5501
    PJSIP/102-00000043             WE     guest            small-room       guest-menu       5502

If somebody says "I hear only music", look for the `w`: the host is missing, or came in through 6000.
If somebody says "nobody hears me", look for the `m`: they pressed 1.

## Who does not get in

| Reason | The caller hears |
|---|---|
| The host has locked the room with 2. | "the conference is locked" |
| `max_members` people are inside. | the same |
| The PIN was wrong three times. | "invalid PIN", then the call ends |

Asterisk has no message of its own for a full room. If somebody reports a locked room and nobody has locked
it, count the people.

The third case is missing in the log. Somebody can try PINs all night and leave no trace.
`exercises/24/practice/24-wrong-pin.conf` adds one. 4241 is a second door to the same room, for guests:

```ini
[meeting-door]
exten = s,1,Answer()
    same = n,ConfBridge(meeting,small-room,guest,guest-menu)
    same = n,Hangup()

; h runs when the call is over, however it ended.
exten = h,1,ExecIf($["${CONFBRIDGE_RESULT}" = "FAILED"]?Log(WARNING,Meeting room: ${CALLERID(num)} did not get in))
```

    WARNING[...] Ext. h: Meeting room: 5502 did not get in

`h` is an extension that runs at the end of each call in its context. `ConfBridge` leaves its result in
`CONFBRIDGE_RESULT`. The line also appears when somebody hangs up at the question for the PIN, so one
line means little, and twenty in a row mean a lot. If you like it, let 6000 go to `meeting-door` as well. And choose a PIN with six digits
or more for a room that can be reached from outside.

## Sound in a conference

Asterisk mixes the sound of all people 50 times a second and sends
everybody the mix without their own voice. That costs computing power.
For a room with ten people it is negligible. With hundreds it is not.

The most common problem is an **echo**: somebody uses a loudspeaker, and
their microphone picks up the others. Find the person by muting one after
the other:

```bash
sudo asterisk -rx "confbridge mute 6105 PJSIP/102-00000005"
```

## Homework

::: homework
### Problem 1 — Read the profiles

Answer without trying:

1. A guest dials 6000 and enters the right PIN. The host has not arrived.
   Can two guests talk to each other?
2. The host's connection breaks. What happens to the others?
3. Which number does a guest need who should come in later, after the host
   has pressed 2?

### Problem 2 — A room that records

3242 opens a room called `training` that records itself. Tell the people
before they enter. `exercises/24/homework/01-recorded-room.conf`.

### Challenge — Invite somebody

Write an extension `3243` for the host: it calls phone 103 and puts it
into the room 6105 without a PIN. The application `Originate` starts a new
call from the dialplan.
:::

Stuck or finished? Open the
[homework solutions page](24-conference-rooms-solutions.html).
