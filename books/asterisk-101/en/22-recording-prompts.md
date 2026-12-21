# 22. Recording your own prompts

Voice menus, announcements and greetings need recordings. The easiest
microphone is the phone on your desk. This chapter gives you numbers to
record and play a hundred prompts.

## Prompts by number

| Dial | What happens |
|---|---|
| 7501 | records prompt 01, until you press `#` |
| 7601 | plays prompt 01 |
| 7502, 7602 | the same for prompt 02, and so on up to 99 |

`exercises/22/extensions.d/prompts.conf`:

```ini
[prompts]
; 75XX: record prompt XX. Press # to stop.
exten = _75XX,1,Answer()
    same = n,Wait(1)
    same = n,Playback(vm-rec-temp)
    same = n,Record(recordings/prompt-${EXTEN:2}.wav,0,120,k)
    same = n,NoOp(Recording ended with ${RECORD_STATUS})
    same = n,Hangup()

; 76XX: play prompt XX back.
exten = _76XX,1,Answer()
    same = n,Wait(1)
    same = n,Playback(recordings/prompt-${EXTEN:2})
    same = n,GotoIf($["${PLAYBACKSTATUS}" = "SUCCESS"]?done)
    same = n,Playback(invalid)
    same = n(done),Hangup()
```

`Record(name.wav,silence,maximum,options)`:

- `recordings/prompt-01.wav` is stored in
  `/var/lib/asterisk/sounds/custom/`. The package made `recordings/` a
  link to this directory, the only one for sounds in which Asterisk may
  write.
- `0`: do not stop at silence. You may pause.
- `120`: at most two minutes.
- `k`: keep the recording if the caller hangs up.

After `Playback`, the variable `PLAYBACKSTATUS` is `SUCCESS` or `FAILED`.
If there is no such prompt, the caller hears "invalid".

## How did the recording end?

The `NoOp` line writes the reason to the console:

    [7501@office:5] NoOp("PJSIP/101-00000005", "Recording ended with DTMF")

| `RECORD_STATUS` | Why it ended |
|---|---|
| `DTMF` | The caller pressed `#`. |
| `TIMEOUT` | The maximum was reached, here two minutes. |
| `SILENCE` | Nobody spoke for the time given in the second value. With `0` this never happens. |
| `HANGUP` | The caller hung up. You do not see it here, because after a hang-up the dialplan does not go on to the `NoOp` line. |

With a `3` in place of the `0`, the recording stops after three seconds of
silence, and Asterisk cuts this silence off. That suits a short message,
but not a prompt: you may pause to breathe.

Now try something that happens in every office. Record prompt 01, then
dial 7501 again, change your mind after the beep, and hang up at once. Dial
7601. In our test we heard "invalid". Look at the file:

```bash
ls -l /var/lib/asterisk/sounds/custom/
```

Output:

    -rw-r--r-- 1 asterisk asterisk     44 Dec 12 21:02 prompt-01.wav
    -rw-r--r-- 1 asterisk asterisk 168596 Dec 12 21:02 prompt-02.wav

44 bytes are the header of a WAV file without any sound. `Record` empties
the old file when it starts, not when it ends, and `k` keeps what there is. The
old greeting is gone. If you hang up two seconds later, you get a file with
two seconds of noise, and callers hear that.

## Listen first, then replace

The remedy is to record somewhere else first.
`exercises/22/practice/22-safe-record.conf` adds the numbers `422101` to
`422199`:

```ini
[prompts]
; 4221XX: record a draft of prompt XX. The old prompt stays until you press 1.
exten = _4221XX,1,Answer()
    same = n,Wait(1)
    same = n(again),Record(recordings/draft-${EXTEN:4}.wav,0,120)
    same = n,NoOp(Draft ended with ${RECORD_STATUS})
    same = n(listen),Playback(recordings/draft-${EXTEN:4})
    same = n,Read(KEY,vm-review,1,,1,10)
    same = n,GotoIf($["${KEY}" = "1"]?keep)
    same = n,GotoIf($["${KEY}" = "2"]?listen)
    same = n,GotoIf($["${KEY}" = "3"]?again)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
    same = n(keep),Set(DIR=${ASTDATADIR}/sounds/recordings)
    same = n,System(mv "${DIR}/draft-${EXTEN:4}.wav" "${DIR}/prompt-${EXTEN:4}.wav")
    same = n,GotoIf($["${SYSTEMSTATUS}" = "SUCCESS"]?saved)
    same = n,Playback(something-terribly-wrong)
    same = n,Hangup()
    same = n(saved),Log(NOTICE,Prompt ${EXTEN:4} replaced by ${CALLERID(num)})
    same = n,Playback(vm-msgsaved)
    same = n,Hangup()
```

1. The recording goes to `draft-01.wav`. The prompt in use stays as it is.
2. You hear the draft, then `vm-review`: press 1 to accept, 2 to listen
   again, 3 to record again. The same recording is used by voicemail.
3. Only after the 1, `mv` puts the draft in the place of the prompt. If you hang
   up earlier, nothing changes.
4. `Log` writes who replaced which prompt:

       NOTICE[...] Ext. 422101: Prompt 01 replaced by 5501

`System` runs a command of the Linux shell. That is dangerous with
text that a caller can choose. Here the only variable part is
`${EXTEN:4}`, and the pattern `_4221XX` lets nothing through but two digits.
`SYSTEMSTATUS` is `SUCCESS` if the command worked.

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/22/practice/22-safe-record.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

The file adds to the context `[prompts]`. Once the office includes it (next
section), these numbers work as well.

## Who may record?

Everybody who can dial 75XX can replace the greeting of the company. So
this is a context of its own, `[prompts]`, and only the office includes
it. Add one line to `[office]` in
`/etc/asterisk/extensions.d/phones.conf`:

Output:

    [office]
    include = out-emergency
    include = internal
    include = services
    include = prompts
    ...

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/22/extensions.d/prompts.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

Dial 7501 and say: "Welcome. For support, press 1. For a conference room,
press 2. For the front desk, press 0." Press `#`. Then dial 7601. You will use this
prompt in Chapter 27.

## A good recording

- Write the text down first and read it aloud twice.
- Put the purpose before the key: "for support, press 1". The listener
  waits for the word "support" and only then needs the number.
- Short. Four choices are enough for one menu.
- Use a quiet room and a phone with a cable, not a hands-free set.
- Keep the text with the number of the prompt in a file. In a year nobody
  remembers what prompt 14 is for.

## Files from somewhere else

You can also use a recording made on a computer, or by a professional
speaker. Asterisk needs WAV with one channel, 16 bits, and 8000 samples
per second. `sox` converts it:

```bash
sudo apt install sox
sox greeting.wav -r 8000 -c 1 -b 16 prompt-01.wav
sudo install -o asterisk -g asterisk -m 644 prompt-01.wav /var/lib/asterisk/sounds/custom/
```

Phone calls with G.722 carry 16000 samples per second. For better quality,
add a second version with the ending `.wav16` and `-r 16000`:

```bash
sox greeting.wav -r 16000 -c 1 -b 16 -t wav prompt-01.wav16
sudo install -o asterisk -g asterisk -m 644 prompt-01.wav16 /var/lib/asterisk/sounds/custom/
```

Asterisk chooses the file that fits the call. If you replace one of the two
later, replace the other one as well.

### Cut the ends, set the volume

A recording made by phone starts with a moment of silence and ends with the
click of the key. Some are loud, others quiet. `sox` repairs both:

```bash
cd /var/lib/asterisk/sounds/custom
sox prompt-02.wav /tmp/new.wav silence 1 0.1 1% reverse silence 1 0.1 1% reverse gain -n -3
soxi -D prompt-02.wav /tmp/new.wav
```

Output:

    10.534500
    4.999500

```bash
sudo install -o asterisk -g asterisk -m 644 /tmp/new.wav prompt-02.wav
```

`silence 1 0.1 1%` removes everything before the first sound that is louder than
one percent. `sox` can only do this at the start, so `reverse` turns the
recording around, the end is cut, and the second `reverse` turns it back.
`gain -n -3` makes the loudest place in every prompt equally loud. Our test file was a
tone with silence around it. A noisy room needs more than 1%, for example 3%.
Listen to `/tmp/new.wav` before you install it: too high a value cuts off
quiet first sounds.

## Other languages

The spoken messages that came with the package are English. Asterisk looks
for sounds in a directory with the name of the language, for example
`sounds/id/`, and takes the English one if a file is missing. The language
belongs to the phone, in `pjsip.conf`:

    language=id

You can fill that directory step by step with your own recordings, using
the same file names: `vm-intro`, `vm-nobodyavail`, and so on. Put them in
`/usr/share/asterisk/sounds/id/`.

::: try-this
Record the same sentence twice: once with the phone at your mouth, and
once from a distance of half a metre. Compare them. Then decide where the
microphone should be.
:::

## When it does not work

| What you see | What to check |
|---|---|
| `File recordings/prompt-01 does not exist in any format` | The name, and the directory `/var/lib/asterisk/sounds/custom/`. |
| `Unable to open ... Permission denied` while recording | The directory must belong to `asterisk`. |
| 76XX says "invalid", but the file exists | Its size. 44 bytes is an empty recording. |
| A converted file plays much too fast or too slowly | It does not have 8000 samples per second. Check with `soxi file.wav`. |

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — Four prompts

Write the texts for these prompts and record them as 02 to 05: the office
is closed; please hold the line; all colleagues are busy; thank you for
calling.

### Problem 2 — Use one

Replace `ss-noservice` at the number 5500 (Chapter 13) with your prompt
"the office is closed".

### Challenge — Do not overwrite by accident

Change 75XX so that it refuses to record if the prompt already exists, and
says so. The function `STAT(e,filename)` tells you whether a file exists.
It needs the full path. Add a second number that deletes nothing, but
renames the old prompt.
:::

Continue with [Chapter 23](23-music-on-hold.html).
