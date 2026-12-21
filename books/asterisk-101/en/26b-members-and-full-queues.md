# 26b. Members, breaks and full queues

A queue works only as well as its list of members. In the morning people log
in, at noon they eat, and in the evening somebody forgets to log out. This
page gives them short numbers for that, and the caller a sensible answer when
nobody can come to the phone.

The files are `exercises/26/practice/26b-queues.conf` and
`exercises/26/practice/26b-members.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26b-queues.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26b-members.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "queue reload all"
sudo asterisk -rx "dialplan reload"
```

`queues.conf` needs the line `#include "26?-queues.conf"` from
[26a](26a-strategies-and-timing.html). The new queue is called `helpdesk`. It
has no fixed members.

## One number to come and go

Chapter 26 has `*80` and `*81`. One number is easier to remember:

```ini
exten = *84,1,Answer()
    same = n,Wait(1)
    same = n,Set(ME=PJSIP/${CHANNEL(endpoint)})
    same = n,AddQueueMember(helpdesk,${ME},,,${CALLERID(name)})
    same = n,GotoIf($["${AQMSTATUS}" = "MEMBERALREADY"]?leave)
    same = n,Playback(agent-loginok)
    same = n,Hangup()
    same = n(leave),RemoveQueueMember(helpdesk,${ME})
    same = n,Playback(agent-loggedoff)
    same = n,Hangup()
```

`AddQueueMember` leaves its result in `AQMSTATUS`. If the phone was already in
the queue, the same number logs it out. The last argument is a name. With it,
`queue show` and the log say `Store` in place of `PJSIP/103`.

## A break with a reason

`*851` is coffee, `*852` lunch, `*853` paperwork, and `*86` ends the break:

```ini
exten = _*85[1-3],1,Answer()
    same = n,Wait(1)
    same = n,Set(REASON=${CUT(BREAKS,-,${EXTEN:3})})
    same = n,PauseQueueMember(,PJSIP/${CHANNEL(endpoint)},,${REASON})
    same = n,GotoIf($["${PQMSTATUS}" = "NOTFOUND"]?nobody)
    same = n,Playback(activated)
    same = n,Hangup()
```

`BREAKS` is a global variable with the value `coffee-lunch-paperwork`.
`CUT(BREAKS,-,2)` divides it at each `-` and takes the second part, `lunch`.
`CUT` wants the name of the variable, without `${}`. The first argument of
`PauseQueueMember`, the queue, is empty. That means *all* queues of this
phone. Somebody at lunch is at lunch for everybody.

    Store (PJSIP/103) (dynamic) (paused:lunch was 7 secs ago) (Not in use) ...

| | `*84`: log out | `*85`: break |
|---|---|---|
| Phone rings for the queue | no | no |
| Still in the list | no | yes, with the reason |
| Meaning | the working day is over | back soon |

## When may a caller wait?

`joinempty` decides who may enter, and `leavewhenempty` who must leave. What
does *empty* mean? We called queues with one member in four states:

| The only member is | `yes` | `no` | `strict` |
|---|---|---|---|
| free | waits | waits | waits |
| in a call | waits | waits | waits |
| paused | waits | refused | refused |
| switched off | waits | **waits** | refused |

`no` is not enough. If all phones are switched off at night and nobody has
logged out, callers wait until the time is over. `helpdesk` uses `strict` for
both settings. With it, a forgotten logout does no harm.

`leavewhenempty` is checked between two attempts. When both members took a
break during a call, the phone that was ringing rang to its end, and then the
caller left with `LEAVEEMPTY`.

## An answer for each ending

```ini
exten = 4269,1,Answer()
    same = n,Set(WHO=${CALLERID(num)})
    same = n,Queue(helpdesk,,,,180)
    same = n,Log(NOTICE,Queue helpdesk ended for ${WHO}: ${QUEUESTATUS})
    same = n,GotoIf($["${QUEUESTATUS}" = "FULL"]?full)
    same = n,GotoIf($["${QUEUESTATUS}" = "TIMEOUT"]?timeout)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(full),Playback(please-try-call-later)
    same = n,Hangup()
    same = n(timeout),Playback(vm-nobodyavail)
    same = n,Goto(helpdesk-keys,1,1)
```

The line with `Log` only runs if nobody talked to the caller. So
`messages.log` becomes a list of everybody who was turned away:

```bash
sudo grep "Queue helpdesk ended" /var/log/asterisk/messages.log
```

Output:

    ... NOTICE[3797][C-0000001b] Ext. 4269: Queue helpdesk ended for 5501: JOINEMPTY
    ... NOTICE[4093][C-0000002c] Ext. 4269: Queue helpdesk ended for 5501: LEAVEEMPTY

The sounds are from the package. For customers, record your own (Chapter 22)
that say what to do next.

## "Please call me back"

Nobody likes to wait. The setting `context=helpdesk-keys` in the queue allows
keys: if a waiting caller presses one, Asterisk looks for it in this context.

```ini
[helpdesk-keys]
exten = 1,1,Set(DB(callback/${STRFTIME(,,%Y%m%d-%H%M%S)})=${CALLERID(num)})
    same = n,Log(NOTICE,${CALLERID(num)} asks to be called back)
    same = n,Playback(auth-thankyou&vm-goodbye)
    same = n,Hangup()
exten = 0,1,Goto(internal,5501,1)
```

1 stores the number with the time as the key, 0 goes to the front desk.

```bash
sudo asterisk -rx "database show callback"
```

Output:

    /callback/20261212-152730                         : 5501

Two conditions: the caller must know about the keys, so mention them in
`periodic-announce`. And somebody must read the list and delete what is done,
with `database del callback` and the key.

## The diary of the queue

Asterisk writes every event of every queue into `/var/log/asterisk/queue_log`:

    1797132994|1797132994.401|helpdesk|NONE|ENTERQUEUE||084000000001|1
    1797132998|1797132994.401|helpdesk|Store|CONNECT|4|1797132994.402|4
    1797133029|1797132994.401|helpdesk|Store|COMPLETEAGENT|4|31|1

The fields are: time, number of the call, queue, member, event, and details.
The time counts seconds since 1970. `date -d @1797132994` translates it.

| Event | Details |
|---|---|
| `ENTERQUEUE` | (empty), caller, position |
| `CONNECT` | seconds waited, channel, seconds of ringing |
| `COMPLETEAGENT`, `COMPLETECALLER` | seconds waited, seconds talked, position at the start. The name says who hung up. |
| `RINGNOANSWER` | milliseconds of ringing |
| `RINGCANCELED` | milliseconds of ringing, until the caller left |
| `ABANDON` | position, position at the start, seconds waited. The caller hung up. |
| `EXITWITHKEY`, `EXITWITHTIMEOUT`, `EXITEMPTY` | a key, too long, nobody left |
| `PAUSE`, `UNPAUSE` | the reason |

Here, 084000000001 waited for four seconds and talked to the store for 31.
Everything that belongs to one caller has the same second field:

```bash
sudo grep 1797132994.401 /var/log/asterisk/queue_log
```

Count what you want to know:

```bash
sudo grep "|helpdesk|" /var/log/asterisk/queue_log | grep -c "|ABANDON|"
sudo grep "|RINGNOANSWER|" /var/log/asterisk/queue_log | cut -d'|' -f4 | sort | uniq -c
```

The second command shows who lets the phone ring, and how often. Look for a
reason before you look for a culprit.

::: try-this
Log in with 102 and 103. Call 4269 from 101, and take a break on 102 and 103
while 101 is waiting. What does the caller hear, and when? Find the call in
`queue_log`.
:::

## Homework

::: homework
### Problem 1 — Read the diary

`exercises/26/homework/26b-01-queue-log.txt` is the log of less than two
minutes. How many callers were there, and what happened to each? Who was at
the desk?

### Problem 2 — The team leader

3266 says three numbers: how many members are logged in to `helpdesk`, how many
are free, and how many callers are waiting. It writes them into the log as
well. Look at `QUEUE_MEMBER` and `QUEUE_WAITING_COUNT` with
`core show function`. `exercises/26/homework/26b-02-team-leader.conf`.

### Challenge — Lights out

3267 logs out all members of `helpdesk`, whoever they are. `QUEUE_MEMBER_LIST`
gives their names, with commas between them. `SHIFT` takes the first one out of
such a list.
:::

Stuck or finished? Open the
[homework solutions page](26b-members-and-full-queues-solutions.html).
