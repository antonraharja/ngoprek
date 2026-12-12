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

## Who may record?

Everybody who can dial 75XX can replace the greeting of the company. So
this is a context of its own, `[prompts]`, and only the office includes
it. Add one line to `[office]` in
`/etc/asterisk/extensions.d/phones.conf`:

    [office]
    include = out-emergency
    include = internal
    include = services
    include = prompts
    ...

    $ sudo install -o asterisk -g asterisk -m 640 exercises/22/extensions.d/prompts.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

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

    $ sudo apt install sox
    $ sox greeting.wav -r 8000 -c 1 -b 16 prompt-01.wav
    $ sudo install -o asterisk -g asterisk -m 644 prompt-01.wav /var/lib/asterisk/sounds/custom/

Phone calls with G.722 carry 16000 samples per second. For better quality,
add a second version with the ending `.wav16` and `-r 16000`:

    $ sox greeting.wav -r 16000 -c 1 -b 16 -t wav prompt-01.wav16
    $ sudo install -o asterisk -g asterisk -m 644 prompt-01.wav16 /var/lib/asterisk/sounds/custom/

Asterisk chooses the file that fits the call. If you replace one of the two
later, replace the other one as well.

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
