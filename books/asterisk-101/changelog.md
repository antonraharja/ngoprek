# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Continuation pages for Part 3, in English and Indonesian, with practice files,
  homework and solutions: 09a, 09b, 10a, 10b, 12a, 13a, 13b, 13c.
- Continuation pages for Part 4: 14a, 15a, 15b, 16a, with recorded logs and SIP
  messages.
- Continuation pages for Part 5: 17a, 18a, 19a, 19b, with SIP recordings of one call
  on both servers, number formats, a second account and a second provider.
- `exercises/14/calls.sh` (one line for each call in `full.log`) and
  `exercises/15/ladder.sh` (one line for each SIP message).

### Changed

- Chapters 09, 10 and 12 to 19 link to their continuation pages. Chapter 12 also
  removes the practice files of Chapters 09 and 10.

## [1.0.0] - 2026-12-12

### Added

- Chapters 01 to 33 in seven parts, homework solutions and seven projects, in
  English and Indonesian. The topics follow an earlier book of the
  same name from 2016; text and configuration are new.
- Configuration files for Asterisk 22 with PJSIP on Ubuntu Server 26.04,
  tested with calls between Asterisk 22.5.2 servers. Not tested: DAHDI with a
  real card (Chapter 20), video calls (Chapter 29) and the FreePBX installation
  (Chapter 33).
