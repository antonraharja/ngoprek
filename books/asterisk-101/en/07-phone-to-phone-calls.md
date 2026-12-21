# 07. Phone-to-phone calls

One phone can talk to the server. Now several phones talk to each other.
You also meet the idea that the rest of the book is built on: a phone can
only dial what its context contains.

## Three accounts

`exercises/07/pjsip.conf` has the account from Chapter 6 and two more:

| Account | Name | Context |
|---|---|---|
| 101 | Front Desk | `office` |
| 102 | Office Two | `office` |
| 103 | Store | `store` |

Each consists of the same three sections. That is a lot of repetition.
Chapter 11 removes it.

## The dialplan

`exercises/07/extensions.conf` contains two contexts:

```ini
; Phones in the office can call every phone, and the test number 1000.
[office]
exten = 1000,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,Hangup()

exten = 101,1,Dial(PJSIP/101,20)
    same = n,Hangup()

exten = 102,1,Dial(PJSIP/102,20)
    same = n,Hangup()

exten = 103,1,Dial(PJSIP/103,20)
    same = n,Hangup()

; The store phone can only call the front desk.
[store]
exten = 101,1,Dial(PJSIP/101,20)
    same = n,Hangup()
```

`Dial(PJSIP/102,20)` does the main work of a phone system: it calls the
endpoint 102, waits up to 20 seconds for an answer, and connects the two
legs. `PJSIP` is the name of the driver.

Phones 101 and 102 start in `[office]` and find four extensions there.
Phone 103 starts in `[store]` and finds one. For the store, 102 does not
exist.

## Try it

Set your own passwords, install the files and reload:

```bash
nano exercises/07/pjsip.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/07/*.conf /etc/asterisk/
sudo asterisk -rx "pjsip reload"
sudo asterisk -rx "dialplan reload"
```

Connect a second device as 102, for example the app on your mobile phone
if 101 is the program on your computer. Open the console, and call 102
from 101:

    -- Executing [102@office:1] Dial("PJSIP/101-00000000", "PJSIP/102,20") in new stack
    -- Called PJSIP/102
    -- PJSIP/102-00000001 is ringing
    -- PJSIP/102-00000001 answered PJSIP/101-00000000
    -- Channel PJSIP/102-00000001 joined 'simple_bridge' basic-bridge <1084328e-...>
    -- Channel PJSIP/101-00000000 joined 'simple_bridge' basic-bridge <1084328e-...>

There are two channels, one for each leg. When 102 answers, both join a
**bridge**, the thing that lets them hear each other. The rest of the
long name in angle brackets is a random identification.

::: note
With only two devices, change the account of one of them when you need
103. Delete the account on the phone and enter the other one.
:::

## A call that is refused

Connect a phone as 103 and dial 102:

    NOTICE: ... 103: Call (UDP:192.168.1.101:5060) to extension '102' rejected
    because extension not found in context 'store'.

No line starts with `Executing`. There was nothing to execute. This is how
permissions work in Asterisk: there is no list of forbidden numbers, only
contexts that contain a number or do not.

::: try-this
Call from 103 to 101, then from 101 to 103. Which of the two would stop
working if you removed the context `[store]`? Try it.
:::

## What a context is not

The context of a phone decides what the phone can **dial**. It does not
decide who can dial the phone. 103 is in `store`, but the office can call
it, because `[office]` contains a line for 103.

Remember the direction:

```flowchart
N a oval 0 0 Phone 103|dials 101
N b action 0 1 context of 103|[store]
N c decision 0 2 101 in|[store]?
N d action 0 3 Dial(PJSIP/101)
N e oval 1 2 refused
E a b route=down
E b c route=down
E c d label=yes
E c e label=no
```

## Answered, busy, no answer

Try three calls from 101 to 102 and watch the console:

- Reject the call on 102: `Everyone is busy/congested at this time`.
- Let it ring: after 20 seconds, `Nobody picked up in 20000 ms`.
- Switch off the app on 102 and wait for two minutes: Asterisk does not
  even try. It has no address for 102.

In all three cases the caller simply hears the call end. Chapter 9 gives
them an explanation.

## More on this chapter

One page looks at `Dial` more closely: several phones in a row, limits, and typical
mistakes:

- [07a Dial in detail](07a-dial-in-detail.html)

## Homework

::: homework
### Problem 1 — A fourth phone

Add an account 104, named "Warehouse", in the context `warehouse`. Start
from `exercises/07/homework/01-phone-104.conf`.

### Problem 2 — Who may call the warehouse?

Change the dialplan:

- The office can call 104.
- The store can call 104 as well as 101.
- The warehouse can call 101 and 103, nobody else.

Start from `exercises/07/homework/02-warehouse-calls.conf`.

### Challenge — Test every pair

Draw a table with the four phones as rows (who calls) and as columns (who
is called). Fill in what should work. Then find out for every cell without
making a single call. The command is
`dialplan show 102@store`.
:::

Stuck or finished? Open the
[homework solutions page](07-phone-to-phone-calls-solutions.html).
