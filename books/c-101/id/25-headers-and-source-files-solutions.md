# 25. Header file dan beberapa source file — Solusi PR

Folder solusi ada di `exercises/25/homework/solutions/`. Setiap folder
berisi semua file programnya, sudah selesai, dan `main.c`-nya memuat
perintah compile. Hanya file yang berubah yang ditampilkan di sini.

## Soal 1 — Modul suhu

**Soal.** Tulis kedua fungsi konversi di `convert.c`. Header dan
`main.c` sudah tersedia.

**Cara berpikir.** Header sudah menetapkan nama, parameter, dan tipe
nilai kembalinya, jadi tinggal isinya, satu rumus per fungsi. `main.c`
di-compile berdasarkan header dan tidak peduli bagaimana fungsinya
bekerja. Itulah inti pemecahan file: satu file bisa berubah tanpa
menyentuh yang lain.

Perhatikan aritmetikanya. Di `5 / 9` kedua angkanya `int`, jadi hasilnya
`0` (Bab 12). Menulis `5.0 / 9.0` menjaga setiap langkah tetap `double`.

**Solusi yang dikerjakan.** `convert.c`:

```c
// Homework 25, problem 1 -- solution.
//
// Each function is one formula. The numbers are written as 9.0, 5.0 and
// 32.0, so every step is done in double; with 9 / 5 in int the result
// would be 1.

#include "convert.h"

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

double fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}
```

Compile dari folder `c-work`-mu dengan kedua file `.c`:

    gcc -std=c17 -Wall -Wextra -pedantic -o convert exercises/25/homework/01-temperature/main.c exercises/25/homework/01-temperature/convert.c
    ./convert

Output:

    100.0 C = 212.0 F
    -40.0 C = -40.0 F
    98.6 F = 37.0 C

**Kesalahan umum.**

- Menulis `(fahrenheit - 32) * (5 / 9)`. Tanda kurungnya membuat `5 / 9`
  menjadi pembagian `int` yang hasilnya `0`, dan baris terakhir mencetak
  `98.6 F = 0.0 C`. GCC tidak memberi warning.
- Hanya meng-compile `main.c`. Linker melaporkan
  ``undefined reference to `celsius_to_fahrenheit'``.
- Tidak menulis `#include "convert.h"` di `convert.c`. Program tetap
  ter-compile, tapi GCC tidak bisa lagi memeriksa definisinya terhadap
  prototype.

## Soal 2 — Tulis header-nya

**Soal.** `textstats.h` kosong kecuali guard-nya. Tulis header itu supaya
`main.c` dan `textstats.c` bisa di-compile.

**Cara berpikir.** Mulai dari error pertama `main.c`:

    exercises/25/homework/02-write-the-header/main.c:13:28: error: implicit declaration of function 'count_vowels' [-Wimplicit-function-declaration]

`main.c` memanggil fungsi yang tidak punya prototype, error yang sama
dengan `#include <stdio.h>` yang tertinggal di Bab 10. Prototype adalah
baris pertama definisi dengan `;` sebagai ganti isinya, jadi salin ketiga
baris pertama itu dari `textstats.c`.

Tinggal `bool`. Kedua file melaporkan `unknown type name 'bool'`, dan
`textstats.c` juga `'false' undeclared`. `bool`, `true`, dan `false`
berasal dari `<stdbool.h>`. Prototype `is_palindrome` memakai `bool`,
jadi header itu sendiri harus meng-include `<stdbool.h>`, sebelum
prototype tersebut. Header yang membutuhkan header lain
meng-include-nya: dengan begitu setiap file bisa meng-include
`textstats.h` tanpa perlu tahu apa saja kebutuhannya.

**Solusi yang dikerjakan.** `textstats.h`:

```c
// Homework 25, problem 2 -- solution.
//
// One prototype per function that textstats.c defines, copied from its
// first line with a ; at the end. bool is not built into C17: it comes
// from <stdbool.h>, so the header includes it itself. Every file that
// includes textstats.h then has bool, without knowing where it came from.

#ifndef TEXTSTATS_H
#define TEXTSTATS_H

#include <stdbool.h>

int count_vowels(const char text[]);
int count_words(const char text[]);
bool is_palindrome(const char text[]);

#endif
```

Output:

    vowels: 6
    words: 6
    palindrome: 1

**Kesalahan umum.**

- Lupa `;` sesudah prototype. Baris berikutnya lalu dibaca sebagai sisa
  definisi fungsi, dan GCC melaporkan error yang membingungkan di file
  yang meng-include header itu, seperti
  `expected '=', ',', ';', 'asm' or '__attribute__' before '{' token` di
  awal `main`. Kalau sebuah error menunjuk baris yang benar tepat sesudah
  `#include`, periksa akhir header-nya.
- Menambahkan `#include <stdbool.h>` hanya ke `main.c`. `main.c` lalu
  ter-compile, tapi `textstats.c` tidak, dan file berikutnya yang memakai
  header itu menemui error yang sama.
- Menulis isi fungsi ke dalam header. Di sini memang ter-compile, tapi
  program tidak lagi bisa di-link: isinya juga ada di `textstats.c`.

## Soal 3 — Perbaiki link-nya

**Soal.** Header-nya mendefinisikan sebuah variabel dan sebuah fungsi,
jadi kedua object file memilikinya, dan linker melaporkan:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccCWrcUR.o:(.bss+0x0): multiple definition of `greetings_made'; /tmp/ccV5jXey.o:(.bss+0x0): first defined here
    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccCWrcUR.o: in function `print_greeting':
    greet.c:(.text+0x0): multiple definition of `print_greeting'; /tmp/ccV5jXey.o:main.c:(.text+0x0): first defined here
    collect2: error: ld returned 1 exit status

**Cara berpikir.** Tanyakan untuk setiap hal di header: apakah file lain
membutuhkannya?

- `greet` dipanggil oleh `main.c`: prototype-nya tetap di header.
- `print_greeting` hanya dipanggil oleh `greet`. Fungsi ini pindah ke
  `greet.c`, menjadi `static`, dan keluar sepenuhnya dari header.
- `greetings_made` pindah ke `greet.c` dan menjadi `static`. `main.c`
  mendapatkan angkanya lewat fungsi baru, `greeting_count`, yang
  prototype-nya masuk ke header.

Dengan begitu tidak ada definisi yang tersisa di header, dan setiap
definisi ada sekali saja. `#include <stdio.h>` juga pindah ke `greet.c`,
satu-satunya file yang mencetak dengannya; `main.c` sudah
meng-include-nya sendiri.

**Solusi yang dikerjakan.** `greet.h`:

```c
// Homework 25, problem 3 -- solution.
//
// The header now only declares. The definition of print_greeting and
// the counter moved to greet.c, so each exists once in the whole
// program. print_greeting is only used inside greet.c, so it is static
// there and not in the header at all. The counter is reached through
// greeting_count().

#ifndef GREET_H
#define GREET_H

void greet(const char name[]);
int greeting_count(void);

#endif
```

`greet.c`:

```c
// Homework 25, problem 3 -- solution: the greet module.
//
// greetings_made and print_greeting are static: private to this file.

#include <stdio.h>

#include "greet.h"

static int greetings_made = 0;

static void print_greeting(const char name[]) {
    printf("Hello, %s!\n", name);
}

void greet(const char name[]) {
    greetings_made++;
    print_greeting(name);
}

int greeting_count(void) {
    return greetings_made;
}
```

`main.c`:

```c
// Homework 25, problem 3 -- solution: main.c calls greeting_count()
// instead of reading the counter.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/25/homework/solutions/03-fix-the-link/main.c exercises/25/homework/solutions/03-fix-the-link/greet.c
// Run:     ./greet

#include <stdio.h>

#include "greet.h"

int main(void) {
    greet("Keiko");
    greet("Budi");
    printf("Greetings so far: %d\n", greeting_count());
    return 0;
}
```

Output:

    Hello, Keiko!
    Hello, Budi!
    Greetings so far: 2

**Kesalahan umum.**

- Hanya membuat salinan di `greet.c` menjadi `static` dan membiarkan
  `int greetings_made;` di header. GCC berhenti dengan
  `error: static declaration of 'greetings_made' follows non-static declaration`:
  header bilang "dibagi", file `.c` bilang "privat".
- Menaruh `static void print_greeting(const char name[]);` di header.
  Fungsi static tidak bisa dipakai file lain, jadi prototype itu tidak
  berguna di sana, dan GCC memberi warning di `main.c`:
  `'print_greeting' declared 'static' but never defined [-Wunused-function]`.
- Menyelesaikannya dengan `extern int greetings_made;` di header. Program
  bisa di-link, tapi melanggar aturan soalnya: `main.c` masih bisa
  mengubah penghitungnya.

## Soal 4 — Modul penghitung

**Soal.** Modul yang menyimpan total berjalan dan jumlah nilai di antara
pemanggilan.

**Cara berpikir.** Nilainya harus bertahan dari satu pemanggilan ke
pemanggilan berikutnya, jadi tidak bisa berupa variabel lokal: variabel
lokal mulai dari awal di setiap pemanggilan (Bab 24). Variabelnya
dideklarasikan di luar fungsi. Variabel itu harus terlihat oleh keempat
fungsi dan tidak oleh yang lain, jadi dibuat `static`. Setelah itu setiap
fungsi hanya satu atau dua baris.

**Solusi yang dikerjakan.** `counter.c`:

```c
// Homework 25, problem 4 -- solution.
//
// The total and the count are declared outside the functions, so they
// keep their values between calls (Chapter 24), and static, so only
// this file can see them. Other files change them only through the four
// functions.

#include "counter.h"

static int total = 0;
static int count = 0;

void counter_add(int amount) {
    total += amount;
    count++;
}

int counter_total(void) {
    return total;
}

int counter_count(void) {
    return count;
}

void counter_reset(void) {
    total = 0;
    count = 0;
}
```

Output:

    total 15, count 3
    total 0, count 0
    total 10, count 1

**Kesalahan umum.**

- Mendeklarasikan `total` di dalam `counter_add`. Nilainya mulai dari
  `0` di setiap pemanggilan, dan `counter_total` sama sekali tidak bisa
  melihatnya.
- Tidak menulis `static`. Programnya tetap berjalan, tapi file lain mana
  pun bisa mendeklarasikan `extern int total;` dan mengubahnya, dan file
  kedua dengan `total` miliknya sendiri akan menghasilkan
  `multiple definition of 'total'`.
- Lupa me-reset `count` di `counter_reset`. Baris kedua lalu mencetak
  `total 0, count 3`.

## Tantangan — Pecah sebuah program

**Soal.** Pecah `scores.c` menjadi `stats.h`, `stats.c`, dan `main.c`.

**Cara berpikir.** Kelompokkan fungsinya menurut siapa yang memanggilnya.
`main` memanggil `print_values`, `lowest`, `highest`, dan `average`:
keempatnya bagian publik dan mendapat prototype di header. `sum` hanya
dipanggil oleh `average`, jadi tetap di `stats.c` sebagai fungsi pembantu
`static`. Fungsi ini didefinisikan di atas `average`, jadi tidak perlu
prototype.

Prototype-nya memakai `size_t`. Tipe ini berasal dari `<stddef.h>` (dan
juga didefinisikan oleh `<stdio.h>` dan `<string.h>`, itulah sebabnya
sejauh ini selalu berhasil). Header-nya meng-include `<stddef.h>`
sendiri. Tanpa itu, header hanya berfungsi di file yang kebetulan
meng-include `<stdio.h>` lebih dulu; di file yang meng-include `stats.h`
lebih dulu, GCC melaporkan `unknown type name 'size_t'`.

**Solusi yang dikerjakan.** `stats.h`:

```c
// Homework 25, challenge -- solution: the header of the stats module.
//
// main uses four functions, so they are the public part. sum is only
// used by average, so it is not here.

#ifndef STATS_H
#define STATS_H

#include <stddef.h>

int lowest(const int values[], size_t count);
int highest(const int values[], size_t count);
double average(const int values[], size_t count);
void print_values(const char label[], const int values[], size_t count);

#endif
```

`stats.c`:

```c
// Homework 25, challenge -- solution: the stats module.
//
// sum is a static helper. It comes first in the file, so average can
// call it without a prototype.

#include <stdio.h>

#include "stats.h"

static int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int lowest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < result) {
            result = values[i];
        }
    }
    return result;
}

int highest(const int values[], size_t count) {
    int result = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] > result) {
            result = values[i];
        }
    }
    return result;
}

double average(const int values[], size_t count) {
    return (double) sum(values, count) / count;
}

void print_values(const char label[], const int values[], size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf("\n");
}
```

`main.c`:

```c
// Homework 25, challenge -- solution: main.c holds only main.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/25/homework/solutions/05-split/main.c exercises/25/homework/solutions/05-split/stats.c
// Run:     ./scores

#include <stdio.h>

#include "stats.h"

int main(void) {
    const int SCORES[] = {72, 95, 64, 88, 81};
    size_t count = sizeof(SCORES) / sizeof(SCORES[0]);

    print_values("Scores", SCORES, count);
    printf("Lowest %d, highest %d\n", lowest(SCORES, count), highest(SCORES, count));
    printf("Average %.1f\n", average(SCORES, count));
    return 0;
}
```

Output, sama seperti dari `scores.c`:

    Scores: 72 95 64 88 81
    Lowest 64, highest 95
    Average 80.0

**Kesalahan umum.**

- Menaruh `sum` di header "untuk jaga-jaga". Setiap nama di header adalah
  janji kepada file lain. Batasi header pada apa yang mereka butuhkan;
  fungsi pembantu bisa dibuat publik nanti.
- Menyalin array `SCORES` ke `stats.c` juga. Datanya milik `main`;
  modulnya hanya menerimanya sebagai parameter.
- Tetap menyertakan `scores.c` di perintah compile. File itu punya `main`
  sendiri dan salinan fungsinya sendiri, dan linker melaporkan
  `multiple definition` untuk `main` dan keempat fungsi publik. (Tidak
  untuk `sum`: salinan di `stats.c` bersifat `static`.)

## Selesai?

Itu akhir bab-bab Bagian 5. Programmu sekarang bisa dipecah menjadi
fungsi, menyimpan data di array, mengatur nama mana yang bisa dilihat
setiap bagian, dan tersebar di beberapa file dengan header. Mini-proyek
Bagian 5, [Petualangan Teks](project-04-text-adventure.html), memakai
semuanya dalam satu permainan.
