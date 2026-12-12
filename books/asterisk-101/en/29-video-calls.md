# 29. Video calls

Linphone and many other phones have a camera. Asterisk can pass on the
picture. It needs one line of configuration, and it has clear limits.

::: note
The configuration was loaded on a real server. Calls with real cameras were
not tested.
:::

## Switch it on

Add the video codecs to the template `[phone]`.
`exercises/29/pjsip.conf` is the main file from Chapter 11 with one
changed line:

    allow=g722,ulaw,alaw,h264,vp8

H.264 and VP8 are the two codecs that almost every video phone knows. The
first common one is used.

    $ sudo install -o asterisk -g asterisk -m 640 exercises/29/pjsip.conf /etc/asterisk/
    $ sudo asterisk -rx "pjsip reload"
    $ sudo asterisk -rx "pjsip show endpoint 101" | grep ' allow '
     allow                              : (g722|ulaw|alaw|h264|vp8)

::: note
If you use the settings for a server behind NAT from Chapter 16, do not
replace your file. Change the `allow` line in your own `pjsip.conf`.
:::

In the settings of the phone, switch on video and one of the two codecs.
Then call from one to the other, and turn on the camera.

## Asterisk does not convert pictures

Asterisk converts sound between codecs: one phone speaks G.722, the other
G.711, and both understand each other. It does **not** do that with video.
It only passes the packets on. So:

- Both phones must support the **same** video codec. Otherwise the call
  has sound and no picture.
- Voicemail, voice menus and the waiting time in a queue have no picture.
- The telephone network has no picture either. A call through the provider
  is sound only.

In the SDP (Chapter 15) you see a second `m=` line:

    m=audio 17944 RTP/AVP 9 0 101
    m=video 17946 RTP/AVP 96
    a=rtpmap:96 H264/90000

If the answer contains `m=video 0`, the other side refused the video.

## How much does it need?

| | Data rate in each direction |
|---|---|
| A voice call with G.711 | about 90 kbit/s |
| A small video call | about 500 kbit/s |
| A large video call (720p) | about 1500 kbit/s |

The sound and the picture of every call go through the server, once in
and once out for each phone. Over Wi-Fi with a weak signal the picture
freezes first, and the sound continues.

Video also uses more ports: four per leg instead of two. If you use many
video calls, make the range in `rtp.conf` larger, and the one in the
firewall with it.

## The front door

The most useful application in an office is a door station with a camera. It
is a SIP phone with one button. Give it an account and a context that can
only call the front desk, as for the lobby phone in Chapter 12. When a
visitor presses the button, the phone at the front desk rings and shows
the picture. Many door stations open the door when a certain key is
pressed during the call.

## Conferences with video

ConfBridge can show video in two ways, with the setting `video_mode` in the
bridge profile:

- `follow_talker`: everybody sees the person who is talking.
- `sfu`: everybody receives the pictures of all others and the phone
  arranges them. This needs phones that can do it, such as a browser with
  WebRTC, and much more bandwidth.

For meetings with many cameras, a separate program such as Jitsi Meet is
the better tool. Asterisk is a phone system.

::: try-this
During a video call, run `pjsip show channelstats`. How many lines does
each channel have now? Cover the camera with your hand. Does the number of
packets change?
:::

## Homework

This chapter has no solutions page.

::: homework
### Problem 1 — Is it enough?

Your internet connection has 10 Mbit/s up. Three colleagues work from home
and have large video calls with three people in the office at the same
time. What does the connection of the office need to carry in each
direction?

### Problem 2 — Sound yes, picture no

Two phones have a call with sound and without a picture. List the places
you would look at, in order, with the command for each.

### Challenge — A door station

Write the account and the context for a door station: it can only call
5501, and nobody can call it except the front desk.
:::

Continue with the [Part 6 project](project-05-support-desk.html).
