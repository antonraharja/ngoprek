# 13. Logic in the dialplan

The office closes at five. A colleague forwards calls while travelling. To
handle this, the dialplan has to look at the clock, remember values, and
reuse steps without copying them.

## Time

`GotoIfTime` jumps when the current time is inside a range:

    GotoIfTime(times,weekdays,days of the month,months?label)

| Example | Meaning |
|---|---|
| `08:00-17:00,mon-fri,*,*` | Monday to Friday, 8 to 17 |
| `*,sat&sun,*,*` | the weekend |
| `*,*,17,aug` | 17 August |
| `*,*,24-31,dec` | the last week of December |

`*` means *any*. The last minute of a time range still counts:
`08:00-17:00` ends when the clock shows 17:01.

The office number 5500 rings the front desk during office hours. At other
times it says that the number is not in service:

```ini
exten = 5500,1,GotoIfTime(08:00-17:00,mon-fri,*,*?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(open),Gosub(ring-phone,s,1(101,20))
    same = n,Hangup()
```

The server's clock and time zone decide, so check `date` if 5500 does the
wrong thing.

## A subroutine

"Ring a phone, then handle busy and no answer" is needed for 5501 to 5504
and for 5500. Write it once, and call it with `Gosub`:

```ini
[ring-phone]
exten = s,1,Dial(PJSIP/${ARG1},${ARG2})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,Playback(vm-nobodyavail)
    same = n,Return()
    same = n(busy),Busy(10)
    same = n,Return()
```

    Gosub(context,extension,priority(argument1,argument2))

`Gosub(ring-phone,s,1(101,20))` jumps to extension `s` in `[ring-phone]`.
There, `${ARG1}` is `101` and `${ARG2}` is `20`. `Return()` goes back to
the step after the `Gosub`. `s` is the usual name for an extension that is
not dialled by anybody.

In old examples you will find `Macro()` for this purpose. It was removed
in Asterisk 21.

## Remember something

Channel variables disappear when the call ends. **AstDB** is a small
database inside Asterisk that keeps values, even after a restart. A value
has a family and a key, like a folder and a file name:

    Set(DB(forward/5502)=5503)        ; store
    ${DB(forward/5502)}               ; read, empty if it does not exist
    ${DB_DELETE(forward/5502)}        ; read and delete

With this, people can forward their calls from their own phone:
`*725503` forwards to 5503, `*73` ends it.

```ini
[services]
exten = _*72550[1-4],1,Answer()
    same = n,Set(DB(forward/${CALLERID(num)})=${EXTEN:3})
    same = n,Wait(1)
    same = n,Playback(call-forwarding&is-set-to)
    same = n,SayDigits(${EXTEN:3})
    same = n,Hangup()

exten = *73,1,Answer()
    same = n,Set(OLD=${DB_DELETE(forward/${CALLERID(num)})})
    same = n,Wait(1)
    same = n,Playback(call-forwarding&de-activated)
    same = n,Hangup()
```

`${CALLERID(num)}` is the extension of the phone that dials, so everybody
can only forward their own number. The pattern `_*72550[1-4]` accepts
only our own extensions as the target. Without that limit, somebody could
forward the office phone to an expensive number in another country.

## Use what was stored

`[internal]` looks in the database before it rings:

```ini
[internal]
exten = _550[1-4],1,NoOp(Internal call from ${CALLERID(num)} to ${EXTEN})
    same = n,Set(TARGET=${EXTEN})
    same = n,ExecIf($["${DB(forward/${EXTEN})}" != ""]?Set(TARGET=${DB(forward/${EXTEN})}))
    same = n,Gosub(ring-phone,s,1(1${TARGET:2},20))
    same = n,Hangup()
```

`ExecIf(condition?application)` runs one application if the condition is
true, and goes on with the next line in any case. So `TARGET` is the
number that was dialled, unless there is a forwarding.

## Install and try

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

From 102, dial `*725503`. You hear "call forwarding is set to", and the
number. Look into the database:

```bash
sudo asterisk -rx "database show forward"
```

Output:

    /forward/5502                                     : 5503
    1 results found.

Now call 5502 from 101:

    -- Executing [5502@office:2] Set("PJSIP/101-00000001", "TARGET=5502") in new stack
    -- Executing [5502@office:3] ExecIf("PJSIP/101-00000001", "1?Set(TARGET=5503)") in new stack
    -- Executing [5502@office:4] Gosub("PJSIP/101-00000001", "ring-phone,s,1(103,20)") in new stack
    -- Executing [s@ring-phone:1] Dial("PJSIP/101-00000001", "PJSIP/103,20") in new stack

Dial `*73` from 102 to end it.

::: note
Some phones keep `*` codes for themselves and do not send them. If nothing
appears in the console, look for "feature codes" or "dial plan" in the
settings of the phone.
:::

::: try-this
Forward 5502 to 5503, and 5503 to 5502. What happens when somebody calls
5502? Predict it from the dialplan, then try.
:::

## The four tools

| Tool | Question it answers |
|---|---|
| `GotoIf` | Is this condition true? Then jump. |
| `ExecIf` | Is this condition true? Then do one thing. |
| `GotoIfTime` | Is it this time of the day or week? Then jump. |
| `Gosub` | Can I reuse these steps? |

## More on this chapter

Three pages go deeper, with more examples and homework:

- [13a Opening hours and holidays](13a-opening-hours.html)
- [13b Subroutines](13b-subroutines.html)
- [13c A memory for the dialplan](13c-astdb.html)

## Homework

::: homework
### Problem 1 — Lunch break

3131 rings 101 from 08:00 to 12:00 and 13:00 to 17:00. During lunch it
plays `please-try-call-later`, at other times `ss-noservice`.
`exercises/13/homework/01-lunch-break.conf`.

### Problem 2 — Do not disturb

`*78` turns "do not disturb" on for the caller's extension, `*79` turns it
off. 3132 rings 5502 unless it is on.
`exercises/13/homework/02-do-not-disturb.conf`.

### Challenge — Count the calls

Every call to 3134 adds one to a number in the database and says it.
`exercises/13/homework/03-visitor-counter.conf`.
:::

Stuck or finished? Open the
[homework solutions page](13-logic-solutions.html).
