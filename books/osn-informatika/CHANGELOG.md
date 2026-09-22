# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2026-09-22

### Added
- First release. Indonesian-language OSN Informatika preparation book with
  17 chapters in five parts, each chapter carrying "Coba ini" prompts, a
  homework section, and a separate solutions page:
  - Bagian 1 — Dasar pemrograman C++ (bab 01–07): toolchain setup, first
    program, variables and input, branching, loops, functions, arrays and
    `vector`.
  - Bagian 2 — Berpikir komputasional (bab 08–10): decomposition, pattern
    recognition, abstraction, flowcharts and pseudocode, hand tracing and
    step counting with a constraint-to-complexity table.
  - Bagian 3 — Pemecahan masalah (bab 11–13): brute force, greedy,
    dynamic programming.
  - Bagian 4 — Teori bilangan (bab 14–15): modular arithmetic, fast modular
    exponentiation, Fermat's little theorem, GCD/LCM, Euclid and extended
    Euclid.
  - Bagian 5 — Kombinatorika (bab 16–17): sum and product rules,
    complement, inclusion-exclusion, permutations, combinations, Pascal's
    triangle, binomials modulo a prime.
- Five mini-projects, one per part: Statistik Nilai, Flowchart Soal OSN,
  Satu Soal Tiga Pendekatan, Kalkulator Teori Bilangan, Penghitung Susunan.
- 201 runnable C++17 exercise files under `book-src/exercises/` plus
  starter/finished pairs under `book-src/projects/`. Every file compiles
  with `g++ -std=c++17 -O2 -Wall`, except one chapter 02 homework file that
  is deliberately broken as an error-reading exercise.

### Changed
- Callout labels in `book-src/assets/style.css` translated to Indonesian
  ("Catatan", "Perhatian", "Coba ini").
