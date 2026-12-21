# 26. Queues

Three customers call at once and two people answer the phone. The third
one should wait, hear music, and get the first person who is free. That is
a **queue**.

## The queue

`exercises/26/queues.conf`:

```ini
[general]
persistentmembers=yes

[queue-template](!)
musicclass=company
timeout=15
retry=5
wrapuptime=5
ringinuse=no
joinempty=yes
leavewhenempty=no
announce-frequency=45
announce-position=yes
announce-holdtime=no

[support](queue-template)
strategy=rrmemory
maxlen=4
member=PJSIP/101,0,Front Desk
member=PJSIP/102,0,Office Two
```

The template `[queue-template]` holds the general settings:

| Setting | Meaning |
|---|---|
| `musicclass` | The hold music from Chapter 23. |
| `timeout=15` | Ring one person for 15 seconds, |
| `retry=5` | then wait 5 seconds and try the next. |
| `wrapuptime=5` | After a call, leave the person alone for 5 seconds. |
| `ringinuse=no` | Do not ring phones that are in a call. |
| `joinempty=yes` | Callers may wait even if nobody is there. |
| `announce-frequency=45` | Every 45 seconds, tell the caller their position. |

`[support]` has at most four waiting callers (`maxlen`), and two members.
`strategy` decides who is rung next. It belongs in the queue, not in the
template: Asterisk uses the first `strategy` line that it finds, so a queue
cannot replace the one of its template.

The most useful strategies:

| `strategy` | Who is rung |
|---|---|
| `ringall` | everybody at once |
| `rrmemory` | one after the other, and the next caller continues where the last one stopped |
| `leastrecent` | the person whose last call is the longest ago |
| `fewestcalls` | the person with the fewest calls |
| `linear` | always in the order of the list |

`rrmemory` distributes the calls evenly. *rr* means *round robin*.

## Into the queue

```ini
[services]
; 2100: wait for the support team, five minutes at most.
exten = 2100,1,Answer()
    same = n,Queue(support,,,,300)
    same = n,NoOp(Queue ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

`Queue(name,options,URL,announcement,timeout)`. The fifth argument is the
longest waiting time, 300 seconds. After that, the call continues with the
next line, and `QUEUESTATUS` says why:

| `QUEUESTATUS` | Meaning |
|---|---|
| `TIMEOUT` | Waited too long. |
| `FULL` | There were already `maxlen` callers. |
| `JOINEMPTY` | Nobody was there, and `joinempty=no`. |
| `LEAVEEMPTY` | The last member left while the caller waited. |

Asterisk must `Answer()` first. Otherwise the caller hears no music.

## Join and leave

Members who are written in `queues.conf` are always in the queue, also when
they are on holiday. It is better if people log in and out with their
phone:

```ini
; *80: this phone joins the queue. *81: it leaves again.
exten = *80,1,Answer()
    same = n,AddQueueMember(support,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loginok)
    same = n,Hangup()

exten = *81,1,Answer()
    same = n,RemoveQueueMember(support,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loggedoff)
    same = n,Hangup()
```

`${CHANNEL(endpoint)}` is the account of the phone that is calling, such as
`103`. So `*80` adds exactly this phone. `persistentmembers=yes` remembers
it after a restart.

## Install and watch

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/26/queues.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/26/extensions.d/queues.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "queue reload all"
sudo asterisk -rx "dialplan reload"
```

Call 2100 from 103 without answering on 101 and 102:

```bash
sudo asterisk -rx "queue show support"
```

Output:

    support has 2 calls (max 4) in 'rrmemory' strategy (0s holdtime, 0s talktime), ...
       Members:
          Office Two (PJSIP/102) (ringinuse disabled) (Ringing) has taken no calls yet
          Front Desk (PJSIP/101) (ringinuse disabled) (Not in use) has taken no calls yet
       Callers:
          1. PJSIP/103-0000000d (wait: 0:11, prio: 0)
          2. PJSIP/103-0000000f (wait: 0:04, prio: 0)

You see the members and what they are doing, and the callers with their
waiting time.

| State | Meaning |
|---|---|
| `Not in use` | free |
| `Ringing` | rings right now |
| `In use` | in a call |
| `Unavailable` | the phone is not connected |
| `paused` | the person takes a break |

::: try-this
Dial `*80` on 103 and look at `queue show support`. The word `dynamic`
appears next to the new member. Dial `*81` to leave again.
:::

## A break

Somebody who gets a coffee should not have to leave the queue.
`PauseQueueMember` and `UnpauseQueueMember` stop the calls for a while. From
the console:

```bash
sudo asterisk -rx "queue pause member PJSIP/102 queue support reason coffee"
sudo asterisk -rx "queue unpause member PJSIP/102 queue support"
```

## How many people do you need?

`queue show` counts since the last restart: `C` completed calls, `A`
abandoned ones, `holdtime` the average waiting time. If `A` grows, people
give up. Either the waiting time is too long, or there are not enough
members at this time of the day. The database from Chapter 21 tells you at
which hour.

## More on this chapter

Two pages go deeper, with more examples and homework:

- [26a Who rings, and when](26a-strategies-and-timing.html)
- [26b Members, breaks and full queues](26b-members-and-full-queues.html)

## Homework

::: homework
### Problem 1 — Which strategy?

1. Two students help out. The experienced colleague should get a call only
   when both are busy.
2. Five people do the same work, and everybody should have the same number
   of calls.
3. Nobody sits at a desk. Whoever is closest to a phone should answer.

### Problem 2 — A queue for sales

`sales` has no fixed members and refuses callers when nobody is logged
in. `*82` logs in, `*83` logs out, 3262 enters the queue.
`exercises/26/homework/01-sales-queue.conf`.

### Challenge — Important customers first

Customers on a list in the database (family `vip`, key is the phone
number) should go to the front of the queue. Look at the variable
`QUEUE_PRIO` in the manual of `Queue`.
:::

Stuck or finished? Open the
[homework solutions page](26-queues-solutions.html).
