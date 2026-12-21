# 14. Log files — Homework solutions

Try every problem on your own first. Look at a few lines of the file
before you write a command, so that you know what to search for.

## Problem 1 — How many calls?

**Problem.** Count the different calls in the file.

**How to think about it.** Each call has its own `C-` number, on many
lines. Print only the numbers, remove repetitions, count.

**Worked solution.**

```bash
grep -o 'C-[0-9a-f]*' exercises/14/sample-full.log | sort -u | wc -l
```

Output:

    6

**Common mistakes.** Leaving out `sort -u`. That counts lines, not calls.
The number is hexadecimal, so `[0-9]*` alone would cut off `C-0000000a`.

## Problem 2 — Refused

**Problem.** Find the calls that the dialplan refused.

**How to think about it.** Chapter 12 wrote a sentence for this case:
"... may not dial ..., or it does not exist".

**Worked solution.**

```bash
grep 'may not dial' exercises/14/sample-full.log
```

There are two: 5503 dialled 9084000000001, and 5504 dialled 88.

**Common mistakes.** Searching for `error`. For Asterisk, nothing went
wrong. It executed the dialplan.

## Problem 3 — What did the customer do?

**Problem.** Find the outside caller, and what they heard first.

**How to think about it.** Calls from outside start in their own context.
`from-provider` appears in the first line of the call. With its `C-` number
you find the rest.

**Worked solution.**

```bash
grep from-provider exercises/14/sample-full.log
grep C-00000006 exercises/14/sample-full.log | grep Playing
```

The caller was 084000000001. At 08:25:09 they heard
`recordings/prompt-01`, the greeting of the voice menu.

**Common mistakes.** Reading all lines from 08:25 on. A second call was
still running at that time, and its lines are in between.

## Challenge — A table of calls

**Problem.** Print the first step of each call.

**How to think about it.** The first step looks like
`[5503@office:1]`. Subroutines also have a step 1, in contexts such as
`ring-phone`, so list the contexts in which calls start.

**Worked solution.**

```bash
grep -E '@(office|store|warehouse|from-provider):1\]' exercises/14/sample-full.log | cut -c2-20,55-
```

`-E` allows `(a|b)`, and `\]` is a literal bracket. `cut` keeps the time
and leaves out the middle.

**Common mistakes.** Searching for `:1]` only. That also finds
`ring-phone` and `dial-out`, so some calls appear twice.

## Done?

You can find out what Asterisk did. When Asterisk did the right thing and
the call still failed, you have to look at what the phones said to each
other. That is [Chapter 15](15-reading-sip.html).
