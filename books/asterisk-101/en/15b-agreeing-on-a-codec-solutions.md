# 15b. Agreeing on a codec — Homework solutions

Try every problem on your own first. The table with the four offers contains
everything you need for problem 1.

## Problem 1 — Who answers what?

**Problem.** Find the answer and the codec for three offers, with
`allow=alaw,g722,ulaw`.

**How to think about it.** Write the list of the server as numbers: `8 9 0`. Cross
out everything the phone did not offer. What is left is the answer.

**Worked solution.**

1. `8 0 101`, alaw is used.
2. `9 0 101`, g722 is used.
3. `488 Not Acceptable Here`. Neither 3 nor 18 is in the list.

**Common mistakes.** Answering `0 8 101` for number 1, because the phone names ulaw
first. The answer has the order of the server.

## Problem 2 — A line for five calls

**Problem.** How much upload do five calls need, and how many fit?

**How to think about it.** One call to the outside has one leg on the internet
line, with 80 kbit/s in each direction. The other leg stays in the office.

**Worked solution.** 5 times 80 is 400 kbit/s, or 40 percent of the upload.
1000 divided by 80 is 12.5, so 12 calls would fill the line.

In practice, plan for half of that. Others also use the line, and sound is the
first to suffer: a web page that arrives late is still complete, a voice is not.

**Common mistakes.** Calculating with the 10 Mbit/s of the download, or with
64 kbit/s, without the envelopes.

## Challenge — Needless work

**Problem.** Both phones know alaw, and Asterisk translates from g722.

**How to think about it.** Follow the `m=audio` lines in order. What does the
server know at the moment when it must choose the codec for 101?

**Worked solution.** The legs are agreed one by one. For 101, the first codec in
the server's list that both sides have is g722. 104 chose alaw on its own leg.
Nobody compares the two.

With `allow=alaw` for account 101, the first leg has to use alaw, and nothing is
translated. Putting alaw *first* in the list is not certain to help: the phone in
this recording keeps to its own order and goes on with g722.

The price: 101 then uses alaw with *everybody*, and loses the better sound with all
other colleagues. For one old phone it is not worth it. Leave it as it is.

**Common mistakes.** Seeing translation as a fault. It is the reason why old and
new phones can talk to each other.

## Done?

Codecs and addresses are agreed, and still there can be silence. Continue with
[Chapter 16](16-no-audio.html).
