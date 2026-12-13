# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A book about building an office phone system with Asterisk, plus the configuration files that go with it. The reader starts with an empty server and ends with phones in several departments, a trunk, a voice menu, queues, voicemail, conference rooms, call records, TLS/SRTP, a firewall and fail2ban. No knowledge of telephony or Linux is assumed. The topics follow an earlier book of the same name from 2016; its text and configuration were not reused.

```bash
../../book.sh rebuild asterisk-101    # build this book
```

## Platform

- Asterisk 22 LTS from the Ubuntu Server 26.04 package (22.5.2), in a VirtualBox VM with a bridged network. No source builds.
- PJSIP only. `chan_sip`, `app_macro` and `app_meetme` do not exist in this version.
- The Ubuntu package loads `app_voicemail.so` and `app_voicemail_odbc.so`; without a `noload` for the second, `VoiceMail()` may be missing (Chapter 28).
- Phones are softphones (Linphone). The practice provider and the branch are a second VM with Asterisk.
- Outputs shown in pages come from real runs. Chapter 20 (DAHDI hardware), Chapter 29 (video) and Chapter 33 (FreePBX) were not run; each of these chapters has a note that says so.

## Example office

| Item | Value |
|---|---|
| Main server, branch or provider, second branch or second provider | 192.168.1.12, 192.168.1.22, 192.168.1.32 |
| Server user | `budi` |
| Accounts and extensions | 101-104 are 5501-5504 (Front Desk, Office Two, Store, Warehouse); 201 is 5601 at the branch |
| Contexts for phones | `office`, `store`, `warehouse` |
| Services | 1000 hello, 70 menu, 71/72 voicemail, `*72`/`*73` forwarding, 75XX/76XX prompts, 77/78 record, 86 echo, 87 music, 88 time, 89 monkeys, 2001-2003 ring groups, 2100 queue, 2200 support desk, `*80`/`*81` queue login, 6000/6001 and 61XX rooms |
| Homework extensions | 3, chapter, problem: 3131 is Chapter 13, problem 1. Continuation pages count on: 3075, 3076, 3135 to 3139, 3155, 3175, 3195, 3265 to 3267, 3275, 3285, 3286 |
| Practice extensions | 4, chapter, number, on continuation pages: 4091 is the first of Chapter 9, 4061 and 4071 to 4079 belong to 06a and 07a, 4051 and 4052 to Chapter 5, 4241 and 4251 to Chapters 24 and 25. 4221 is followed by a prompt number and records a draft first (Chapter 22). `*8550X` picks up the call at one phone (Chapter 25). Also `*74` night switch, `*75`/`*76` short numbers. 417, 4191, 4192 and 4193 are followed by the number to call. 4272 is followed by a moment (MMDDhhmm) and 4282 by an extension. The practice provider has 4181 to 4185. `*84` to `*86` are login and breaks for the queue `helpdesk`. Mailbox 4280 is in the voicemail context `practice`. Prompts 30 to 34 and 40 to 42 belong to 27a |
| Outside line | 9, with Indonesian number formats |

- **No real data**: phone numbers must be visibly made up. Use `0210000XXXX` and `084000000001` style numbers, never one that looks like a real subscriber. Addresses are private or from the documentation ranges (192.0.2.0/24, 198.51.100.0/24, 203.0.113.0/24). Domains are `example.com`.
- **Passwords and PINs** in files are `CHANGE-ME...` placeholders. Chapters 06, 11 and 30 teach `grep CHANGE-ME`, and `projects/06-office-pbx/check.sh` tests for it.

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Indonesian terms**: keep common technical terms in English, with a hyphen before Indonesian affixes (`di-install`, `server-nya`): server, endpoint, extension, context, dialplan, trunk, channel, codec, queue, voicemail, firewall, file, password, log, port, template, homework labels excepted. Code blocks keep the English comments of the files.
- **Numbering**: chapters, their exercise folders, and homework share a zero-padded number.
- **Pedagogy pattern**: each chapter has a "Try this" and a "Homework" section. Chapters whose homework has checkable answers have a solutions page. Each part ends with a project that uses only what was taught up to that point. `project-NN-*` has NN = part number minus one.
- **Continuation pages**: `NNa-slug.md`, `NNb-slug.md` expand Chapter NN without new numbering. In `summary.md` they are children of the chapter, each followed by its solutions page, and the chapter links to them under "More on this chapter". Their files are `exercises/NN/practice/NNa-*.conf` and `exercises/NN/homework/NNa-NN-*.conf`. Do not put them in `exercises/NN/extensions.d/`: chapters install that directory with a wildcard. 06a and 07a come before `extensions.d/` exists (Chapter 09), so their files are included from `extensions.conf` by name; Chapter 09 replaces that file.
- **Exercise layout**: `exercises/NN/` mirrors `/etc/asterisk` (`pjsip.d/`, `extensions.d/`). The first comment lines of each file name its destination. `homework/` holds the starters, `homework/solutions/` the answers.
- **File layout on the server**: `pjsip.conf` (transport, templates, then `#include "pjsip.d/*.conf"`) and `extensions.conf` (`#include "extensions.d/*.conf"`). Templates must stay above the include: files are read in alphabetical order and Asterisk stops reading at the first unknown template, so later files are lost.
- `strategy` of a queue must not be in a template: Asterisk uses the first `strategy` line, the one of the template.
- `exercises/21/practice/21a-sample-calls.sql.txt` is generated data (316 calls, November 2026). The results in 21a come from it, so do not change one without the other.
- SQL files are named `*.sql.txt`: the web host answers 403 for `.sql`.
- Later chapters replace earlier files (`internal.conf` in 12, 13, 28; `phones.conf` in 12, 17, 19). Check the chapters after a change.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `asterisk-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.
