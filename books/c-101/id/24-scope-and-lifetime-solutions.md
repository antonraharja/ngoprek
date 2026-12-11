# 24. Scope dan masa hidup — Solusi PR

File solusi `.c` ada di `exercises/24/homework/solutions/`.

## Soal 1 — Tebak output-nya

**Soal.** Tebak lima baris yang dicetak, lalu periksa.

**Cara berpikir.** Untuk setiap pemakaian `n`, tanyakan deklarasi mana
yang dimaksud: yang terdekat, yang bloknya memuat pemakaian itu. Untuk
penghitungnya, tanyakan apakah variabelnya dibuat lagi di setiap
pemanggilan.

- **A** ada di dalam blok `if`, yang mendeklarasikan `n = 2` miliknya
  sendiri. `n` itu menyembunyikan `n` milik `main`: **2**.
- **B** ada sesudah blok. `n` yang dalam sudah hilang, dan `n` milik
  `main` tidak pernah diubah: **1**.
- **C** memanggil `add_ten(n)`. Parameter `n` adalah variabel lokal
  `add_ten`, diisi salinan 1. Ia menjadi 11 lalu dikembalikan: **11**.
- **D**: `add_ten` mengubah salinannya, bukan `n` milik `main`: **1**.
- **E**: `last` adalah `static`, jadi dibuat sekali dan menyimpan
  nilainya. Loop memanggil `next_number` tiga kali (1, 2, 3, hasilnya
  dibuang), dan pemanggilan di dalam `printf` adalah yang keempat:
  **4**.

**Solusi yang dikerjakan.** Programnya tidak berubah. File solusinya
berisi tebakan di komentar kepalanya:

```c
// Homework 24, problem 1 -- solution.
//
// The program is unchanged; the prediction with the reason for each
// line:
//   A: 2   the inner n, declared in the if block, hides main's n
//   B: 1   the inner n is gone after the block; main's n was never
//          changed
//   C: 11  add_ten works on a copy of n and returns 1 + 10
//   D: 1   the copy changed, main's n did not
//   E: 4   last is static: it keeps counting over the three calls in
//          the loop, and the fourth call returns 4
```

Output:

    A: 2
    B: 1
    C: 11
    D: 1
    E: 4

**Kesalahan umum.**

- Menebak **B: 2**. Itu benar kalau di dalam blok tertulis `n = 2;`.
  Dengan `int n = 2;`, itu variabel baru.
- Menebak **D: 11**. Fungsi mendapat salinan setiap argument (Bab 21).
- Menebak **E: 1**, seolah-olah `static int last = 0;` berjalan di
  setiap pemanggilan. Nilai awal lokal `static` ditetapkan sekali.

## Soal 2 — Perbaiki error scope

**Soal.** Buat program bisa di-compile dengan memperbaiki setiap
variabel yang dipakai di luar scope-nya.

**Cara berpikir.** Compile dan baca setiap error:

    exercises/24/homework/02-fix-scope.c: In function 'print_report':
    exercises/24/homework/02-fix-scope.c:16:42: error: 'count' undeclared (first use in this function)
       16 |     printf("%d of %zu passed\n", passed, count);
          |                                          ^~~~~
    exercises/24/homework/02-fix-scope.c:16:42: note: each undeclared identifier is reported only once for each function it appears in
    exercises/24/homework/02-fix-scope.c: In function 'main':
    exercises/24/homework/02-fix-scope.c:28:35: error: 'best' undeclared (first use in this function)
       28 |         if (i == 0 || scores[i] > best) {
          |                                   ^~~~
    exercises/24/homework/02-fix-scope.c:29:17: warning: unused variable 'best' [-Wunused-variable]
       29 |             int best = scores[i];
          |                 ^~~~
    exercises/24/homework/02-fix-scope.c:33:36: error: 'i' undeclared (first use in this function)
       33 |     printf("Checked %zu scores\n", i);
          |                                    ^

Tiga penyebab:

1. **`count` di `print_report`.** `count` adalah variabel lokal `main`.
   Fungsi lain tidak bisa melihatnya, jadi ia harus masuk sebagai
   parameter.
2. **`best`.** Ia dideklarasikan di dalam `if`, jadi tidak ada di
   kondisi `if` itu sendiri, tidak di putaran berikutnya, dan tidak
   sesudah loop. Warning `unused variable` mengatakan hal yang sama dari
   sisi lain: `best` yang dalam diisi lalu langsung hilang. Deklarasikan
   sekali, sebelum loop, dan di dalam cukup beri nilai. Error sesudah
   loop (`best` di `printf` terakhir) tidak dilaporkan terpisah: "each
   undeclared identifier is reported only once" per fungsi.
3. **`i` sesudah loop.** Penghitungnya milik `for`. Sesudah loop, jumlah
   skor yang diperiksa adalah `count`.

**Solusi yang dikerjakan.**

```c
// Homework 24, problem 2 -- solution.
//
// 1. count is a local variable of main, so print_report cannot see it.
//    It becomes a second parameter.
// 2. best was declared inside the if, so it was gone before the next
//    round and after the loop. It is declared once, before the loop,
//    and only assigned inside.
// 3. i belongs to the for loop. After the loop, the number of scores
//    checked is count.

#include <stdio.h>

void print_report(int passed, size_t count) {
    printf("%d of %zu passed\n", passed, count);
}

int main(void) {
    int scores[5] = {72, 45, 90, 58, 81};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    int passed = 0;
    int best = 0;

    for (size_t i = 0; i < count; i++) {
        if (scores[i] >= 60) {
            passed++;
        }
        if (i == 0 || scores[i] > best) {
            best = scores[i];
        }
    }

    printf("Checked %zu scores\n", count);
    printf("Best score: %d\n", best);
    print_report(passed, count);
    return 0;
}
```

Output:

    Checked 5 scores
    Best score: 90
    3 of 5 passed

`best` mulai dari 0, tapi tes `i == 0 ||` menjadikan skor pertama
sebagai nilai awal yang sebenarnya (Bab 20), jadi daftar bilangan
negatif juga akan berhasil.

**Kesalahan umum.**

- Memperbaiki `best` dengan mendeklarasikannya sebelum loop tapi tetap
  menyisakan `int` di dalam: `int best = scores[i];`. Itu bisa
  di-compile, dengan warning `unused variable` yang masih ada, dan
  mencetak `Best score: 0`: `best` yang dalam men-shadow yang luar.
- Memperbaiki `count` dengan menjadikannya variabel global. Itu bisa
  di-compile, tapi perbaikan untuk "fungsi butuh sebuah nilai" adalah
  parameter.
- Mendeklarasikan `i` sebelum loop supaya bisa dicetak sesudahnya. Itu
  berhasil (`i` bernilai 5 sesudah loop), tapi `count` sudah berisi
  jawabannya, dan `i` bisa tetap di dalam loop.

## Soal 3 — Buang variabel global

**Soal.** Tulis ulang program tanpa variabel global `lives`, dengan
output yang sama.

**Cara berpikir.** Kelompokkan fungsinya menjadi dua:

- **Hanya membaca**: `print_lives` dan `is_game_over`. Keduanya menerima
  `lives` sebagai parameter dan selebihnya tidak berubah.
- **Mengubah**: `lose_life` dan `gain_life`. Keduanya menerima `lives`
  sebagai parameter dan **mengembalikan** nilai yang baru. Mengubah
  parameternya saja hanya mengubah salinannya.

`main` mendeklarasikan `lives` dan menyimpan setiap nilai yang
dikembalikan: `lives = lose_life(lives);`.

**Solusi yang dikerjakan.**

```c
// Homework 24, problem 3 -- solution.
//
// lives is a local variable of main. Functions that only read it take
// it as a parameter; functions that change it also return the new
// value, and main stores it. Every change to lives is now visible in
// main as an assignment.

#include <stdbool.h>
#include <stdio.h>

int lose_life(int lives) {
    puts("Hit!");
    return lives - 1;
}

int gain_life(int lives) {
    puts("Extra life!");
    return lives + 1;
}

void print_lives(int lives) {
    printf("Lives: %d\n", lives);
}

bool is_game_over(int lives) {
    return lives <= 0;
}

int main(void) {
    int lives = 3;

    print_lives(lives);
    lives = lose_life(lives);
    lives = lose_life(lives);
    print_lives(lives);
    lives = gain_life(lives);
    print_lives(lives);
    printf("Game over: %d\n", is_game_over(lives));
    return 0;
}
```

Output:

    Lives: 3
    Hit!
    Hit!
    Lives: 1
    Extra life!
    Lives: 2
    Game over: 0

Sekarang setiap fungsi memperlihatkan di kepalanya apa yang dipakainya,
dan setiap perubahan `lives` adalah baris di `main` yang diawali
`lives =`.

**Kesalahan umum.**

- Memanggil `lose_life(lives);` tanpa menyimpan hasilnya. Itu
  di-compile tanpa warning, mencetak `Hit!`, dan `lives` tetap 3.
- Mempertahankan `void lose_life(int lives)` dengan `lives--;` di
  dalamnya. Fungsi mengubah salinannya sendiri, dan `main` tidak pernah
  melihatnya.
- Menghapus baris global dulu lalu meng-compile. Itu cara yang baik
  untuk memulai: GCC mendaftar setiap tempat yang masih memakai variabel
  global itu sebagai `'lives' undeclared`, dan itulah daftar fungsi yang
  perlu diubah.

## Soal 4 — Tiket

**Soal.** Beri nomor tiket dengan fungsi yang mengingat nomor terakhir.

**Cara berpikir.** Fungsinya tidak menerima parameter, tapi
mengembalikan angka yang berbeda di setiap pemanggilan, jadi ia butuh
variabel yang bertahan antar-pemanggilan: lokal `static`, mulai dari 0.
Setiap pemanggilan menambah satu dan mengembalikannya. `main` adalah loop
sentinel dari Bab 20: baca satu baris, berhenti di akhir input atau baris
kosong, kalau tidak buang newline-nya dan cetak tiket. Nomor tiket
terakhir sekaligus adalah jumlah tiketnya.

**Solusi yang dikerjakan.**

```c
// Homework 24, problem 4 -- solution.
//
// next_ticket keeps the last number in a static local. It starts at 0
// once, when the program starts, and every call adds one and returns
// it. main does not count: the last ticket number is the count.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int next_ticket(void) {
    static int last = 0;
    last++;
    return last;
}

int main(void) {
    char name[50] = "";
    int tickets = 0;

    while (true) {
        printf("Name: ");
        if (fgets(name, sizeof name, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (name[0] == '\n') {
            break;
        }
        name[strcspn(name, "\n")] = '\0';

        tickets = next_ticket();
        printf("Ticket %d: %s\n", tickets, name);
    }

    printf("%d tickets given out.\n", tickets);
    return 0;
}
```

    Name: Keiko
    Ticket 1: Keiko
    Name: Budi
    Ticket 2: Budi
    Name: 
    2 tickets given out.

`tickets` di `main` mulai dari 0, jadi tanpa nama program mencetak
`0 tickets given out.`.

**Kesalahan umum.**

- Menghilangkan `static`. Setiap pemanggilan memulai `last` baru dari 0,
  dan setiap tiket bernomor 1.
- Memanggil `next_ticket()` dua kali per nama, sekali untuk barisnya dan
  sekali untuk menghitung. Setiap pemanggilan membagikan nomor baru, jadi
  tiketnya menjadi 1, 3, 5.
- Menjadikan `last` variabel global. Itu berhasil, tapi lalu fungsi mana
  pun bisa mengubah nomor tiketnya. Lokal `static` menyimpannya di dalam
  `next_ticket`.

## Tantangan — Berburu shadow

**Soal.** Temukan dan perbaiki dua bug yang hanya dilaporkan
`-Wshadow`.

**Cara berpikir.** Compile dengan opsi tambahan itu:

    exercises/24/homework/05-shadow-hunt.c: In function 'main':
    exercises/24/homework/05-shadow-hunt.c:26:9: warning: declaration of 'total' shadows a global declaration [-Wshadow]
       26 |     int total = 0;
          |         ^~~~~
    exercises/24/homework/05-shadow-hunt.c:17:5: note: shadowed declaration is here
       17 | int total = 0;
          |     ^~~~~
    exercises/24/homework/05-shadow-hunt.c:32:17: warning: declaration of 'highest' shadows a previous local [-Wshadow]
       32 |             int highest = temps[i];
          |                 ^~~~~~~
    exercises/24/homework/05-shadow-hunt.c:27:9: note: shadowed declaration is here
       27 |     int highest = temps[0];
          |         ^~~~~~~

lalu bandingkan dengan apa yang dicetak program:

    New highest on day 2: 24
    New highest on day 4: 26
    New highest on day 5: 23
    New highest on day 7: 25
    Total 0, average 0.0, highest 21

1. **`total`.** Ada dua: yang global, yang ditambahi `add_reading`, dan
   yang lokal milik `main`, yang menyembunyikan yang global di dalam
   `main` dan tetap 0. Totalnya berakhir di variabel yang tidak dicetak
   `main`. Perbaiki dengan menyisakan satu `total` saja. Karena bab ini
   menyarankan untuk menghindari variabel global, variabel global dan
   `add_reading` dihapus, dan `main` menambah ke `total` miliknya
   sendiri secara langsung.
2. **`highest`.** `int` di dalam `if` mendeklarasikan `highest` baru
   yang hilang di `}`. `highest` yang luar tetap 21, jadi setiap hari
   yang lebih hangat dari 21 dilaporkan sebagai tertinggi baru. Hapus
   `int`-nya.

**Solusi yang dikerjakan.**

```c
// Homework 24, challenge -- solution.
//
// -Wshadow names two hidden variables:
// 1. main's total hid the global total. add_reading added to the
//    global, and main printed its own total, which stayed 0. The global
//    and add_reading go; main adds to its own total.
// 2. The highest inside the if was a new variable, gone at the closing
//    brace, so main's highest stayed 21 and every day above 21 counted
//    as a new highest. The inner declaration becomes an assignment.

#include <stdio.h>

int main(void) {
    int temps[7] = {21, 24, 19, 26, 23, 18, 25};
    size_t days = sizeof(temps) / sizeof(temps[0]);
    int total = 0;
    int highest = temps[0];

    for (size_t i = 0; i < days; i++) {
        total += temps[i];
        if (temps[i] > highest) {
            highest = temps[i];
            printf("New highest on day %zu: %d\n", i + 1, highest);
        }
    }

    printf("Total %d, average %.1f, highest %d\n",
           total, (double) total / days, highest);
    return 0;
}
```

Output:

    New highest on day 2: 24
    New highest on day 4: 26
    Total 156, average 22.3, highest 26

**Kesalahan umum.**

- Hanya menghapus baris `int total = 0;` milik `main`. Itu juga
  di-compile tanpa warning dan mencetak total yang benar, karena `main`
  lalu memakai yang global. Gejalanya hilang, tapi variabel global-nya
  tetap ada, dan fungsi mana pun masih bisa mengubahnya.
- Hanya memperbaiki bug `total`. Totalnya benar, tapi baris "new
  highest" masih salah. Compile lagi dengan `-Wshadow` sesudah setiap
  perbaikan sampai tidak ada pesan.
- Mengganti nama variabel dalam menjadi `new_highest`. Warning-nya
  hilang, dan bug-nya tetap: `highest` yang luar tetap tidak pernah
  diperbarui.

## Selesai?

Sekarang kamu bisa menentukan di mana setiap variabel bisa dipakai dan
berapa lama ia hidup, mengenali dan menghindari shadowing, mengganti
variabel global dengan parameter dan nilai kembalian, dan menyimpan
nilai antar-pemanggilan dengan lokal `static`. Bab berikutnya, **Header
file dan beberapa file sumber**, memecah program menjadi beberapa file
`.c`, di mana `static` menentukan apa yang disimpan setiap file untuk
dirinya sendiri.
