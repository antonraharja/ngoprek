# 26a. Who rings, and when

Chapter 26 has a table of strategies. On paper, they all sound reasonable.
The differences appear when somebody does not answer. This page sends the
same calls through different queues and looks at who rings at which second.

## Five queues, the same people

`exercises/26/practice/26a-queues.conf` defines one queue for each strategy.
Their members are 102, 103 and 104, so you call from 101.

    $ sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26a-queues.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26a-strategies.conf /etc/asterisk/extensions.d/
    $ sudo nano /etc/asterisk/queues.conf

Add one line at the end of `queues.conf`:

    #include "26?-queues.conf"

Then reload:

    $ sudo asterisk -rx "queue reload all"
    $ sudo asterisk -rx "dialplan reload"

4261 is `linear`, 4262 `rrmemory`, 4263 `leastrecent`, 4264 `fewestcalls` and
4265 `ringall`.

::: warn
Write `strategy` into each queue, never into a template. Asterisk uses the
**first** `strategy` line that it finds, and the lines of the template come
first. With other settings, the last line counts. `queue show` tells you
which strategy a queue really has.
:::

## When everybody answers

Five calls in a row to each queue. Who answered?

| Strategy | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| `linear` | 102 | 102 | 102 | 102 | 102 |
| `rrmemory` | 102 | 103 | 104 | 102 | 103 |
| `leastrecent` | 102 | 103 | 104 | 102 | 103 |
| `fewestcalls` | 102 | 103 | 104 | 102 | 103 |

Three of the four look the same. Now the test that matters.

## When nobody answers

One call of 75 seconds. All three phones ring, but nobody picks up:

| Strategy | First | Second | Third | Fourth |
|---|---|---|---|---|
| `linear` | 102 | 103 | 104 | 102 |
| `rrmemory` | 102 | 103 | 104 | 102 |
| `leastrecent` | 102 | 102 | 102 | 102 |
| `fewestcalls` | 102 | 102 | 102 | 102 |
| `ringall` | all | all | all | all |

With `leastrecent` and `fewestcalls`, only one phone rings, again and again.
It is logical: 102 has the fewest calls, did not answer, and *still* has the
fewest calls. If 102 is at lunch and has not logged out, every caller
waits for an empty chair while two colleagues are free.

Use these two only together with

    autopause=yes

Then Asterisk pauses a member who did not answer, and the next attempt goes
to somebody else. We repeated the test with it:

    [15:14:38] Called PJSIP/102
    [15:14:53] Nobody picked up in 15000 ms
    [15:15:05] Called PJSIP/103
    [15:15:07] PJSIP/103-00000050 answered PJSIP/101-0000004e

    Office Two (PJSIP/102) ... (paused:Auto-Pause was 21 secs ago) (Not in use)

102 stays paused until somebody ends it. [26b](26b-members-and-full-queues.html)
shows how, from the phone. Without such a number, do not use `autopause`.

## Second by second

The call to 4261 again, as the console showed it:

| Second | What happens |
|---|---|
| 0 | 102 rings |
| 15 | `timeout`: 102 stops ringing |
| 20 | `retry` is over. The caller hears that they are next. |
| 27 | 103 rings |
| 42 | 103 stops |
| 47 | 104 rings |
| 62 | 104 stops |
| 67 | The caller hears that they are next. |
| 74 | 102 rings again |

- An attempt takes `timeout` plus `retry`, here 20 seconds.
- **While an announcement plays to the first caller, no phone rings.** It cost
  seven seconds, twice. `announce-frequency` sets how often.
- In 74 seconds, phones rang for only 45.

For a small team that sits next to the phone, `retry=1` and
`announce-frequency=90` lose less time. Do not make `timeout` too short. Count how
many seconds you need from the other side of the room to your phone.

`wrapuptime=5` is the pause *after* a conversation. With it, the second
caller is not connected at the moment when the first one hangs up, and there
is time to write a note.

## Helpers

A member can have a **penalty**. It is the second value after `member=`:

```ini
[try-helper](queue-template)
strategy=rrmemory
timeout=10
retry=2
member=PJSIP/102,0,Office Two
member=PJSIP/103,0,Store
member=PJSIP/104,1,Warehouse
```

A lower penalty comes first. We expected that 104 rings when 102 and 103 do
not answer. It does not:

| 4266 | Phones that ring |
|---|---|
| 102 and 103 are free, and nobody answers | 102, 103, 102, 103, 102 ... |
| 102 and 103 are in a call | 104, immediately |

A penalty asks "is somebody with a lower number *available*?", not "did
somebody answer?". A phone that rings without an answer is available.

To bring in the helper after some time, let the caller leave the queue for
a moment and return under other conditions:

```ini
exten = 4267,1,Answer()
    same = n,Queue(try-helper,,,,30)
    same = n,Set(QUEUE_RAISE_PENALTY=1)
    same = n,Queue(try-helper,,,,90,,,,1)
    same = n,NoOp(try-helper ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

`QUEUE_RAISE_PENALTY=1` means: treat everybody below 1 as 1. Now all three are
equal. The last argument of the second `Queue` is the position: the caller
returns to the front and not to the end of the line. Nobody who came later
overtakes them.

::: note
`queuerules.conf` exists for the same purpose: it changes penalties while the
caller waits. In our tests with version 22.5.2, the rules were loaded and
shown by `queue show rules`, but they had no effect on the call. The way
above works.
:::

## What the caller hears

4268 has one member and all announcements:

| Second | Sound | Setting |
|---|---|---|
| 0 | hold music | `musicclass` |
| 20 | the position in the queue, then "thank you" | `announce-position=yes` |
| 47 | a request to wait a little longer | `periodic-announce` |
| 75 | the position again | `announce-frequency=30` |
| 102 | the request to wait again | `periodic-announce-frequency=45` |

The times are a little later than the settings say, because an announcement
waits until the phone has stopped ringing. `periodic-announce` takes the name
of a sound, so you can use your own prompt: `recordings/prompt-12`.

`announce-holdtime=yes` adds an estimated waiting time. It is the average of
the last calls. In a small queue it is often wrong, and a wrong promise is
worse than none.

## Where to start

| Team | Settings |
|---|---|
| 2 to 4 people in one room | `ringall`, `retry=1` |
| 5 people or more, the same work | `rrmemory`, `timeout=15`, `retry=1` |
| one person first, others help | `rrmemory` with penalties, as in 4267 |
| calls counted for each person | `fewestcalls` with `autopause=yes` |

::: try-this
Call 4263 from 101 and do not answer at 102. Pause the member during the call,
with `queue pause member PJSIP/102 queue try-leastrecent`. Who rings next?
:::

## Homework

::: homework
### Problem 1 — Predict it

A queue has three members, A, B and C, `timeout=20`, `retry=5` and no
announcements. A is at lunch and did not log out. B and C answer after three
seconds. When does a caller talk to somebody?

1. `linear`, in the order A, B, C
2. `ringall`
3. `fewestcalls`, and A has the fewest calls
4. `rrmemory`, and the last call went to A

### Problem 2 — Beginners and an expert

102 and 103 are beginners, 104 is the expert. The beginners ring one after the
other. The expert rings when both are in a call, or when the caller has waited
for 40 seconds. After 100 seconds it ends. The number is 3265.
`exercises/26/homework/26a-02-night-team.conf`.

### Challenge — Lost seconds

A caller waits 120 seconds in 4261, and nobody answers. How often does a phone
ring in full length, with `announce-frequency=45` and with 0? Calculate first,
then measure.
:::

Stuck or finished? Open the
[homework solutions page](26a-strategies-and-timing-solutions.html).
