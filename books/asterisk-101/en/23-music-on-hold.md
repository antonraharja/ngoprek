# 23. Music on hold

A caller who is put on hold and hears nothing will think that the line is
dead. Hold music tells them that they are still connected. Asterisk calls
a set of music files a **class**.

## Two classes

`exercises/23/musiconhold.conf`:

```ini
[general]

; The music from the Ubuntu package.
[default]
mode=files
directory=moh

; Your own files.
[company]
mode=files
directory=/var/lib/asterisk/moh/company
sort=randstart
```

- `default` is used when nothing else is chosen. It plays five pieces that
  came with the package.
- `company` plays your own files. `sort=randstart` starts at a random
  file, so that people who call often do not always hear the same
  beginning.
- `mode=files` means that Asterisk reads the files itself. They must be in
  a format it knows, such as WAV with 8000 samples per second.

Create the directory and put music into it. For a start, take two pieces
from the package:

    $ sudo install -d -o asterisk -g asterisk /var/lib/asterisk/moh/company
    $ sudo cp /usr/share/asterisk/moh/macroform-cold_day.gsm /usr/share/asterisk/moh/reno_project-system.gsm /var/lib/asterisk/moh/company/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/23/musiconhold.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/23/extensions.d/music.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "core reload"
    $ sudo asterisk -rx "moh show files"

Dial 87 to listen for one minute:

```ini
[services]
exten = 87,1,Answer()
    same = n,MusicOnHold(company,60)
    same = n,Hangup()
```

## Your own music

    $ sox song.mp3 -r 8000 -c 1 -b 16 song.wav norm -6
    $ sudo install -o asterisk -g asterisk -m 644 song.wav /var/lib/asterisk/moh/company/
    $ sudo asterisk -rx "moh reload"

`sox` needs `libsox-fmt-mp3` for MP3 files. `norm -6` sets the volume a
little below the maximum. Loud music sounds distorted on a phone. Calm
pieces with few instruments work best, because a phone line cuts off the
low and the high tones.

::: warn
Music you bought for yourself may not be played to callers. That is a
public performance, and it needs a licence, in Indonesia as in most
countries. Use music whose licence allows it, or record your own.
:::

A recorded sentence between two pieces is useful: "We will be with you
shortly. Our opening hours are ...". Save it as a file in the same
directory. Asterisk only finds new files after `moh reload`.

## When there is no music

Dial 87 with the console open. We put different mistakes into a class and looked at the result:

| What was wrong | The caller hears | In the console |
|---|---|---|
| A WAV file in stereo | silence | `Not in mono 2` and `Unable to open file` |
| An MP3 file, not converted | silence | `does not exist in any format` |
| The directory is empty | the class `default` | `Music on Hold class '...' not found in memory` |
| The name of the class is misspelled | the class `default` | the same |

A file copied from a music collection, without `sox`, is the first case:

    -- Started music on hold, class 'company', on channel 'PJSIP/101-0000003a'
    WARNING[...] format_wav.c: Not in mono 2
    WARNING[...] res_musiconhold.c: Unable to open file '/var/lib/asterisk/moh/company/song': No such file or directory
    -- Stopped music on hold on PJSIP/101-0000003a

The message `No such file or directory` is misleading: the file is there. Asterisk could not read it, so it tried
the next format and found none. `soxi`, which comes with `sox`, shows what is in a file:

    $ soxi song.wav
    Channels       : 2
    Sample Rate    : 44100
    Precision      : 16-bit

It should say 1, 8000 and 16-bit.

The wrong music is a good sign. If callers hear the pieces from the package in place of yours,
Asterisk did not find your class. `moh show classes` lists the ones it knows. A class without files
is not in the list.

## Who hears which class?

| Situation | Where the class is chosen |
|---|---|
| A phone puts somebody on hold | `moh_suggest=company` in the endpoint of the phone that presses *hold* |
| `Dial` with music instead of ringing | `Dial(PJSIP/102,20,m(company))` |
| A queue | `musicclass=company` in `queues.conf` (Chapter 26) |
| A conference room with one person | `music_on_hold_class=company` in the user profile (Chapter 24) |

Add `moh_suggest=company` to each endpoint in `pjsip.d/phones.conf`, and
reload. Then call 102 from 101, and press *hold* on 101. The console
shows:

    -- Started music on hold, class 'company', on channel 'PJSIP/102-0000000a'

102 hears the music, because 101 pressed the button.

::: note
Some phones play their own music when *they* are put on hold, or send
silence. If the console shows "Started music on hold" and you hear
nothing, the sound is stopped on the way or in the phone. Test with 87.
:::

::: try-this
Listen to the same piece on 87 with two phones at the same time. Do they
play the same moment of the music? What does that tell you about how
Asterisk plays files?
:::

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — A class for the store

Create a class `store` with one piece of music and one announcement about
an offer. Let only phone 103 use it.

### Problem 2 — Is it too loud?

Convert the same piece with `norm -3`, `norm -6` and `norm -12`. Listen to
all three with 87. Which would you like to hear for five minutes?

### Challenge — Only during the day

Make 2002 from Chapter 25 play hold music instead of the ringing tone
during office hours, and the normal tone otherwise. Come back to this
problem after that chapter.
:::

Continue with [Chapter 24](24-conference-rooms.html).
