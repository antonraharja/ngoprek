# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [1.1.1] - 2026-12-21

### Changed

- Terminal examples are split into copyable blocks: commands in `bash`
  blocks without the `$ ` prompt, so they can be pasted and run as they
  are, and what they print in a separate block under "Output:".
- Commands typed into the Asterisk console are shown without the
  `pbx*CLI>` prompt, under "Input:".
- Chapter 02 explains the Output: and Input: labels instead of the `$`
  prompt; Chapter 04 no longer refers to it.
- Chapter 15: "make the call, then press Ctrl+C" is text, not output.
- Chapter 17: the netplan address change is text after the command, not
  a note inside the command.

## [1.1.0] - 2026-12-13

### Added

- Continuation pages for Parts 1 and 2: 02a, 02b, 06a, 07a, about permissions, filters, the
  settings of an account and the options of `Dial`.
- Continuation pages for Part 3, in English and Indonesian, with practice files,
  homework and solutions: 09a, 09b, 10a, 10b, 12a, 13a, 13b, 13c.
- Continuation pages for Part 4: 14a, 15a, 15b, 16a, with recorded logs and SIP
  messages.
- Continuation pages for Part 5: 17a, 18a, 19a, 19b, with SIP recordings of one call
  on both servers, number formats, a second account and a second provider.
- Continuation pages for Part 6: 21a, 26a, 26b, 27a, 28a, with a month of made-up
  call records for practice, and measured tests of the queue strategies.
- `exercises/14/calls.sh` (one line for each call in `full.log`) and
  `exercises/15/ladder.sh` (one line for each SIP message).

### Changed

- Chapters 11, 23, 24, 25 and 29 have new sections with test results: which template
  value wins, broken music files, conference flags and a log line for a wrong PIN, the
  result of a ring group and pickup of one phone, and video offers and answers.
- Chapters 04, 05, 22 and 32 have new sections with test results: why an SSH key is
  refused and which `sshd` file wins, what a reload does with a broken or unreadable file,
  how a recording ends and a practice file that records a draft first, and how fail2ban
  counts, what to check when nobody is blocked, and a ban during a call.
- Chapters 02, 06, 07, 09, 10, 12 to 19, 21 and 26 to 28 link to their continuation pages. Chapter 12 also
  removes the practice files of Chapters 09 and 10.

### Fixed

- Chapter 29: the exercise used `pjsip show channelstats` to look at video. It shows only
  the sound. The exercise now uses the SIP log.
- Chapter 32: the morning report counted an address again after each restart of
  fail2ban (`Restore Ban`).
- Chapter 05: for a failed start, the table pointed to `journalctl`, which does not
  contain Asterisk's own messages. It now points to `messages.log`.
- Chapter 26 and Projects 05 and 06: `strategy` was in the queue template. Asterisk
  uses the first `strategy` line it finds, so a queue could not choose another one,
  and the homework queue `sales` ran with `rrmemory` in place of `ringall`.

## [1.0.0] - 2026-12-12

### Added

- Chapters 01 to 33 in seven parts, homework solutions and seven projects, in
  English and Indonesian. The topics follow an earlier book of the
  same name from 2016; text and configuration are new.
- Configuration files for Asterisk 22 with PJSIP on Ubuntu Server 26.04,
  tested with calls between Asterisk 22.5.2 servers. Not tested: DAHDI with a
  real card (Chapter 20), video calls (Chapter 29) and the FreePBX installation
  (Chapter 33).
