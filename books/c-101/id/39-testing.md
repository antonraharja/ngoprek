# 39. Testing kode C

Setiap program di buku ini sudah di-test dengan tangan: compile,
jalankan, ketik input, lihat output-nya, putuskan apakah benar. Itu
berhasil sekali. Itu tidak berhasil untuk kesepuluh kalinya, setelah
perubahan kecil pada fungsi yang dipakai lima fungsi lain, ketika tidak
ada yang ingat input mana yang penting.

**Test** adalah potongan kode yang memanggil kodemu dengan input yang
sudah diketahui dan memeriksa hasilnya terhadap jawaban yang
seharusnya. **Program test** adalah kumpulan test yang menjalankan
semuanya dan melaporkan mana yang gagal. Ia berjalan dalam satu detik,
sesering yang kamu mau, dan tidak pernah lupa satu kasus pun.

Banyak bahasa datang dengan alat test. C tidak: library standar punya
`assert` (Bab 38), dan tidak ada yang lain. Ada framework test untuk
C, tapi kamu tidak membutuhkannya. Bab ini membuat test runner sekitar
dua puluh baris dan memakainya untuk semuanya:

1. Macro `CHECK` yang melaporkan file, baris dan teks pemeriksaan yang
   gagal, dan sebuah exit status.
2. Program test untuk sebuah modul, di file-nya sendiri.
3. Memilih kasus test: kosong, satu, banyak, batas, input yang salah.
4. Men-test `parse_int` dari Bab 38 dan stack dari Bab 35, termasuk
   jalur error-nya.
5. Menjalankan test di bawah AddressSanitizer, setiap kali.
6. Men-test seluruh program dari luar, dengan file input dan `diff`.
7. Menulis test lebih dulu.

Contoh-contohnya ada di `exercises/39/`.

## Program test pertama

Fungsi yang di-test adalah `is_leap_year`. Sebuah tahun adalah tahun
kabisat kalau habis dibagi 4, kecuali tahun yang habis dibagi 100,
kecuali lagi tahun yang habis dibagi 400. Ini
`exercises/39/01-check.c`:

```c
// Chapter 39 example: a test program with no framework. CHECK(cond)
// counts a check and, when cond is false, prints where it is and what it
// says. main returns EXIT_FAILURE if any check failed.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o check exercises/39/01-check.c
// Run:     ./check

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// The function under test.
bool is_leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

// The test runner: two counters, a function that records one check,
// and a macro that calls it with the text and place of the check.
static int checks_run = 0;
static int checks_failed = 0;

static void check_record(bool ok, const char *text, const char *file, int line) {
    checks_run++;
    if (!ok) {
        checks_failed++;
        fprintf(stderr, "%s:%d: check failed: %s\n", file, line, text);
    }
}

#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)

static void test_is_leap_year(void) {
    CHECK(is_leap_year(2024));          // divisible by 4
    CHECK(!is_leap_year(2023));         // not divisible by 4
    CHECK(!is_leap_year(1900));         // divisible by 100
    CHECK(!is_leap_year(2100));
    CHECK(is_leap_year(2000));          // divisible by 400
    CHECK(is_leap_year(1600));
}

int main(void) {
    test_is_leap_year();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o check exercises/39/01-check.c
./check
```

Output:

    All 6 checks passed.

Program ini punya tiga bagian.

**Fungsi yang di-test**, tidak berubah dari bentuknya di sebuah
program.

**Test runner-nya.** Dua penghitung, `checks_run` dan `checks_failed`,
dan `check_record`, yang menghitung satu pemeriksaan dan mencetak pesan
kalau pemeriksaan itu gagal. Kedua penghitung dan fungsinya `static`:
privat untuk file ini (Bab 25).

**Test-nya.** `test_is_leap_year` berisi satu `CHECK` per kasus,
masing-masing dengan komentar yang mengatakan aturan mana yang
di-test. Pemeriksaannya berupa kondisi biasa: `is_leap_year(2024)`
harus benar, `!is_leap_year(1900)` harus benar. `main` menjalankan
test-nya, lalu mencetak ringkasan dan me-return `EXIT_FAILURE` kalau
ada pemeriksaan yang gagal.

### `CHECK` adalah macro

Bagian barunya adalah baris dengan `#define`:

```c
#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)
```

Bab 25 memakai `#define` untuk nama yang mewakili sebuah nilai.
`#define` dengan kurung langsung setelah namanya adalah **macro
berbentuk fungsi** (function-like macro): ia menerima argumen, dan
setiap pemakaiannya diganti dengan teksnya, dengan argumen yang sudah
diisikan, sebelum program di-compile. `gcc -E` menunjukkan program
setelah penggantian ini. Tiga pemeriksaan terakhir di `01-check.c`
menjadi:

```bash
gcc -E exercises/39/01-check.c | grep 'check_record((' | tail -3
```

Output:

        check_record((!is_leap_year(2100)), "!is_leap_year(2100)", "exercises/39/01-check.c", 41);
        check_record((is_leap_year(2000)), "is_leap_year(2000)", "exercises/39/01-check.c", 42);
        check_record((is_leap_year(1600)), "is_leap_year(1600)", "exercises/39/01-check.c", 43);

Tiga hal di macro itu tidak bisa dilakukan dengan fungsi:

- **`#cond`** mengubah argumennya menjadi string literal, dengan teks
  persis seperti yang ditulis di dalam kurung: `"is_leap_year(2000)"`.
  Ini disebut **stringising**. Fungsi hanya menerima nilainya, `0` atau
  `1`, tidak pernah kode yang menghitungnya.
- **`__FILE__`** adalah nama file sumber, sebagai string. Ia diganti di
  tempat macro dipakai, jadi itu file test-nya.
- **`__LINE__`** adalah nomor baris, sebuah `int`, lagi-lagi dari baris
  tempat `CHECK` ditulis, bukan dari macro-nya.

`(cond)` menjaga kurung di sekitar argumen, supaya kondisi dengan
operator dihitung sebagai satu nilai. Sisa pekerjaannya ada di fungsi
biasa, `check_record`, di mana ia bisa dibaca dan di-debug sebagai
kode normal. Begitulah buku ini memakai macro: setipis mungkin, dan
hanya untuk apa yang tidak bisa dilakukan fungsi.

Macro adalah penggantian teks, tanpa tipe dan tanpa pemeriksaan yang
didapat pemanggilan fungsi. Jaga argumennya tetap sederhana, beri
setiap argumen kurung di teks penggantinya, dan tulis namanya dengan
`ALL_CAPS`, supaya pembaca tahu itu bukan fungsi.

### `CHECK` dibandingkan `assert`

Bab 35 men-test stack dengan `assert`. `CHECK` berbeda dalam tiga hal:

- **Pemeriksaan yang gagal tidak menghentikan program.** Pemeriksaan
  lain tetap berjalan, jadi satu kali jalan menunjukkan setiap
  kegagalan, tidak hanya yang pertama.
- **Ia tidak pernah hilang.** `NDEBUG` menghapus `assert`, beserta
  setiap pemanggilan di dalamnya (Bab 38). `CHECK` adalah macro-mu
  sendiri, dan tetap ada.
- **Ada hitungan dan exit status**, yang bisa dipakai script dan `make`
  (Bab 40).

## Pemeriksaan yang gagal

Test hanya berguna kalau ia bisa gagal.
`exercises/39/02-failing-check.c` punya test yang sama, dan bug yang
umum di `is_leap_year`: aturan untuk 400 tidak ada.

```c
bool is_leap_year(int year) {
    if (year % 100 == 0) {              // BUG: forgets years divisible by 400
        return false;
    }
    return year % 4 == 0;
}
```

```bash
./failing-check
```

Output:

    exercises/39/02-failing-check.c:39: check failed: is_leap_year(2000)
    exercises/39/02-failing-check.c:40: check failed: is_leap_year(1600)
    2 of 6 checks failed.

```bash
echo $?
```

Output:

    1

Setiap kegagalan adalah satu baris dalam bentuk yang dipakai GCC untuk
pesannya, `file:baris: teks`, jadi VS Code mengubahnya menjadi link ke
pemeriksaannya. Teksnya adalah kondisi seperti yang ditulis di test.
Bersama-sama keduanya mengatakan input mana yang memberi jawaban
salah: 2000 dan 1600, dua tahun yang habis dibagi 400. Itu langsung
menunjuk ke aturan yang hilang.

Kegagalan dikirim ke `stderr` dan ringkasannya ke `stdout`, seperti
error dan hasil di Bab 38.

::: try-this
Taruh kesalahan di `is_leap_year` di `exercises/39/01-check.c`: ubah
`year % 4 == 0` menjadi `year % 4 != 0`. Sebelum menjalankannya, tulis
pemeriksaan mana yang kamu kira akan gagal. Lalu jalankan dan
bandingkan.
:::

## Men-test sebuah modul

Program test paling berguna untuk sebuah modul (Bab 35): kode di balik
header, yang dipakai program lain. Test-nya ditaruh di file terpisah
yang dinamai menurut modulnya, `test_<module>.c`, dengan `main`-nya
sendiri. File itu di-compile bersama file `.c` modulnya, **sebagai
pengganti** `main.c` milik program:

    program:  main.c       + parse.c   ->  ./sum
    tests:    test_parse.c + parse.c + check.c  ->  ./test-parse

Modulnya sendiri tidak berubah, dan tidak tahu bahwa ia sedang
di-test. File test hanya memakai apa yang ditawarkan header-nya, sama
seperti pemakai modul yang lain.

Runner-nya pindah ke modulnya sendiri, `check.h` dan `check.c`, supaya
setiap program test bisa memakainya. Ini
`exercises/39/03-test-parse/check.h`:

```c
// Chapter 39 example: the interface of the check module, a minimal test
// runner. A test program includes this file and is compiled with
// check.c.

#ifndef CHECK_H
#define CHECK_H

#include <stdbool.h>

// Records whether cond is true. A failed check prints the file, the
// line and the text of the condition to stderr.
#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)

// Counts one check. Prints a message to stderr when ok is false. Called
// through CHECK, not directly.
void check_record(bool ok, const char *text, const char *file, int line);

// Prints how many checks ran and how many failed. Returns EXIT_SUCCESS
// when none failed, EXIT_FAILURE otherwise, for main to return.
int check_summary(void);

#endif
```

dan `check.c`:

```c
// Chapter 39 example: the check module. The two counters are private to
// this file.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "check.h"

static int checks_run = 0;
static int checks_failed = 0;

void check_record(bool ok, const char *text, const char *file, int line) {
    checks_run++;
    if (!ok) {
        checks_failed++;
        fprintf(stderr, "%s:%d: check failed: %s\n", file, line, text);
    }
}

int check_summary(void) {
    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
```

Macro-nya ada di header, karena setiap file test yang memakainya harus
melihatnya. Ia memanggil `check_record`, yang sekarang menjadi fungsi
biasa modul itu, dengan awalan nama dari Bab 25. `check_summary`
mencetak hasilnya dan me-return exit status, jadi `main` diakhiri
dengan `return check_summary();`.

`parse.h` dan `parse.c` berisi `parse_int` dari Bab 38, tidak berubah.

## Memilih kasus test

Bagian yang sulit dari testing bukan kodenya tapi kasusnya. Menjalankan
fungsi dengan sepuluh input biasa men-test jalur yang sama sepuluh
kali. Bug tinggal di tepi. Untuk setiap fungsi, telusuri daftar ini:

| Jenis | Contoh |
|---|---|
| **Kosong** | string kosong, list kosong, 0 nilai |
| **Satu** | satu karakter, satu elemen, satu node |
| **Banyak** | cukup untuk membuat list membesar beberapa kali |
| **Batas** | nilai pertama dan terakhir yang boleh, dan satu lewat dari masing-masing: 0 dan 100 untuk nilai ujian, `INT_MAX` dan `INT_MAX + 1` |
| **Input salah** | teks yang bukan angka, item yang tidak ada, nilai di luar rentang |
| **Apa yang ditinggalkan kegagalan** | out-parameter setelah `false`, list setelah penghapusan yang gagal |

Sebagian besar sudah muncul di buku ini: empat tempat penyisipan di
Bab 34, list kosong di `list_largest`, loop off-by-one di Bab 22. Test
membuat kasus seperti itu menjadi permanen.

### Men-test `parse_int`

`parse_int` punya janji tertulis, di komentarnya di `parse.h`. Test-nya
memeriksa setiap bagian janji itu. Ini
`exercises/39/03-test-parse/test_parse.c`:

```c
// Chapter 39 example: tests for the parse module. It is compiled with
// parse.c and check.c instead of a program's main.c, and uses parse_int
// only through parse.h. The limits assume a 4-byte int, as on Ubuntu.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-parse exercises/39/03-test-parse/test_parse.c exercises/39/03-test-parse/parse.c exercises/39/03-test-parse/check.c
// Run:     ./test-parse

#include <limits.h>

#include "check.h"
#include "parse.h"

static void test_whole_numbers(void) {
    int n = 0;
    CHECK(parse_int("0", &n) && n == 0);
    CHECK(parse_int("42", &n) && n == 42);
    CHECK(parse_int("-17", &n) && n == -17);
    CHECK(parse_int("+5", &n) && n == 5);
    CHECK(parse_int("007", &n) && n == 7);
}

static void test_spaces(void) {
    int n = 0;
    CHECK(parse_int("  8", &n) && n == 8);  // before the number: allowed
    CHECK(!parse_int("8 ", &n));            // after it: not allowed
    CHECK(!parse_int(" ", &n));
}

static void test_not_numbers(void) {
    int n = 0;
    CHECK(!parse_int("", &n));
    CHECK(!parse_int("abc", &n));
    CHECK(!parse_int("-", &n));
    CHECK(!parse_int("12abc", &n));
    CHECK(!parse_int("4.5", &n));
    CHECK(!parse_int("0x1F", &n));
    CHECK(!parse_int("1 2", &n));
    CHECK(!parse_int("12\n", &n));          // the newline must be removed first
}

static void test_limits(void) {
    int n = 0;
    CHECK(parse_int("2147483647", &n) && n == INT_MAX);
    CHECK(parse_int("-2147483648", &n) && n == INT_MIN);
    CHECK(!parse_int("2147483648", &n));    // one more than INT_MAX
    CHECK(!parse_int("-2147483649", &n));   // one less than INT_MIN
    CHECK(!parse_int("99999999999999999999", &n));  // too large for long
}

static void test_failure_leaves_out_alone(void) {
    int n = 123;
    CHECK(!parse_int("abc", &n));
    CHECK(n == 123);
    CHECK(!parse_int("2147483648", &n));
    CHECK(n == 123);
}

int main(void) {
    test_whole_numbers();
    test_spaces();
    test_not_numbers();
    test_limits();
    test_failure_leaves_out_alone();
    return check_summary();
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-parse exercises/39/03-test-parse/test_parse.c exercises/39/03-test-parse/parse.c exercises/39/03-test-parse/check.c
./test-parse
```

Output:

    All 25 checks passed.

- **Satu fungsi test per jenis kasus.** Namanya mengatakan apa yang
  di-test, dan nomor baris sebuah kegagalan jatuh di kelompok yang
  tepat.
- **`parse_int(...) && n == 42`** memeriksa kedua jawaban dalam satu
  kondisi: ia me-return `true`, dan nilainya benar. `&&` hanya membaca
  `n` kalau pemanggilannya berhasil.
- **Batasnya di kedua sisi.** `INT_MAX` harus berhasil, dan satu lebih
  harus gagal; sama untuk `INT_MIN`. Teks angka-angka itu mengandaikan
  `int` 4 byte, seperti di setiap sistem yang dipakai buku ini, dan
  komentar di atas file mengatakannya.
- **`"12\n"`** adalah test untuk sebuah keputusan: pemanggil harus
  menghapus newline-nya. Kalau suatu saat seseorang mengubah
  `parse_int` supaya menerimanya, pemeriksaan ini melaporkan bahwa
  janjinya berubah.
- **`test_failure_leaves_out_alone`** memeriksa bagian janji yang
  mudah dilupakan: setelah `false`, `*out` masih berisi nilai lamanya.

Untuk melihat bahwa test-nya bisa menangkap sesuatu, hapus pemeriksaan
`if (*end != '\0')` dari `parse.c` dan jalankan lagi:

```bash
./test-parse
```

Output:

    exercises/39/03-test-parse/test_parse.c:24: check failed: !parse_int("8 ", &n)
    exercises/39/03-test-parse/test_parse.c:33: check failed: !parse_int("12abc", &n)
    exercises/39/03-test-parse/test_parse.c:34: check failed: !parse_int("4.5", &n)
    exercises/39/03-test-parse/test_parse.c:35: check failed: !parse_int("0x1F", &n)
    exercises/39/03-test-parse/test_parse.c:36: check failed: !parse_int("1 2", &n)
    exercises/39/03-test-parse/test_parse.c:37: check failed: !parse_int("12\n", &n)
    6 of 25 checks failed.

Enam kegagalan, semuanya teks dengan sesuatu setelah angkanya.
Kembalikan pemeriksaannya sebelum lanjut.

::: try-this
Hapus pemeriksaan lain dari `parse_int` di
`exercises/39/03-test-parse/parse.c`: `value < INT_MIN || value > INT_MAX`,
sisakan `errno == ERANGE`. Pemeriksaan mana yang gagal? Kenapa
pemeriksaan dengan `99999999999999999999` tetap lolos?
:::

## Men-test modul stack

`exercises/39/04-test-stack/` berisi modul stack dari Bab 35, tidak
berubah, dan test-nya ditulis ulang dengan `CHECK`. Ini
`test_stack.c`:

```c
// Chapter 39 example: the stack tests of Chapter 35, written with CHECK.
// A failed check no longer stops the program, so one run shows every
// failure, and the calls inside CHECK run in every build.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/39/04-test-stack/test_stack.c exercises/39/04-test-stack/stack.c exercises/39/04-test-stack/check.c
// Run:     ./test-stack

#include <stdbool.h>
#include <stddef.h>

#include "check.h"
#include "stack.h"

static void test_new_stack_is_empty(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {                    // nothing else can be tested
        return;
    }
    CHECK(stack_count(s) == 0);

    int value = 99;
    CHECK(!stack_pop(s, &value));
    CHECK(!stack_peek(s, &value));
    CHECK(value == 99);                 // a failed pop leaves value alone
    stack_free(s);
}

static void test_one_value(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    int value = 0;
    CHECK(stack_push(s, 7));
    CHECK(stack_count(s) == 1);
    CHECK(stack_pop(s, &value) && value == 7);
    CHECK(stack_count(s) == 0);
    CHECK(!stack_pop(s, &value));       // empty again
    stack_free(s);
}

static void test_last_in_first_out(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    CHECK(stack_push(s, 10));
    CHECK(stack_push(s, 20));
    CHECK(stack_push(s, 30));

    int value = 0;
    CHECK(stack_peek(s, &value) && value == 30);
    CHECK(stack_count(s) == 3);         // peek does not take it off
    CHECK(stack_pop(s, &value) && value == 30);
    CHECK(stack_pop(s, &value) && value == 20);
    CHECK(stack_pop(s, &value) && value == 10);
    CHECK(!stack_pop(s, &value));
    stack_free(s);
}

static void test_many_values(void) {
    struct stack *s = stack_new();
    CHECK(s != NULL);
    if (s == NULL) {
        return;
    }
    // 1000 values: the block grows from 4 to 1024, eight times.
    bool all_pushed = true;
    for (int i = 0; i < 1000; i++) {
        if (!stack_push(s, i)) {
            all_pushed = false;
        }
    }
    CHECK(all_pushed);
    CHECK(stack_count(s) == 1000);

    bool all_in_order = true;
    int value = 0;
    for (int i = 999; i >= 0; i--) {
        if (!stack_pop(s, &value) || value != i) {
            all_in_order = false;
        }
    }
    CHECK(all_in_order);
    CHECK(stack_count(s) == 0);
    stack_free(s);
}

static void test_free_null(void) {
    stack_free(NULL);                   // must not crash
}

int main(void) {
    test_new_stack_is_empty();
    test_one_value();
    test_last_in_first_out();
    test_many_values();
    test_free_null();
    return check_summary();
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/39/04-test-stack/test_stack.c exercises/39/04-test-stack/stack.c exercises/39/04-test-stack/check.c
./test-stack
```

Output:

    All 26 checks passed.

- **Setiap test membuat stack-nya sendiri dan membebaskannya.** Test
  yang berbagi keadaan bergantung pada urutannya, dan kegagalan di
  satu test muncul di test lain.
- **`CHECK(s != NULL)` lalu `return`.** Pemeriksaan tidak menghentikan
  program, jadi test yang tidak bisa lanjut harus menghentikan dirinya
  sendiri; baris berikutnya akan memakai pointer `NULL`.
- **Pemanggilan di dalam `CHECK` tidak masalah.**
  `CHECK(stack_push(s, 10))` selalu memanggil `stack_push`, tidak
  seperti pemanggilan yang sama di dalam `assert`.
- **Loop mengumpulkan satu `bool`.** Memeriksa setiap dari 1000 pop
  dengan `CHECK`-nya sendiri akan mencetak 1000 baris kalau ada yang
  rusak. `all_in_order` mengubahnya menjadi satu pemeriksaan.
- **Satu nilai, tiga nilai, 1000 nilai.** Satu adalah kasus tepi
  tersendiri: stack berubah dari kosong ke satu dan kembali. 1000 push
  membuat bloknya membesar dari 4 ke 1024, jadi `grow` berjalan
  delapan kali.

## Men-test jalur error

Kode yang menangani kegagalan lebih jarang berjalan dibanding kode
lainnya, jadi di sanalah bug paling lama bersembunyi. Setiap cara
sebuah fungsi bisa gagal adalah kasus tersendiri, dengan dua
pertanyaan: apakah ia melaporkan kegagalannya, dan apakah semuanya
masih benar sesudahnya? Test di atas punya kedua jenis:

- **Kegagalannya dilaporkan**: `CHECK(!stack_pop(s, &value))` pada
  stack kosong, `CHECK(!parse_int("abc", &n))`.
- **Tidak ada yang berubah**: `value` masih 99 setelah pop yang gagal,
  `n` masih 123 setelah parse yang gagal, dan count-nya masih 0.
  Modul-modul Bab 35 berjanji tidak mengubah apa-apa saat gagal;
  beginilah janji itu diperiksa.

Beberapa kegagalan sulit dibuat dengan sengaja. `malloc` me-return
`NULL` hanya kalau memori habis, dan test tidak mudah mengaturnya.
Jalur itu diperiksa dengan membaca kodenya (setiap `malloc` punya
`if`, dan `if` itu membebaskan apa yang dibuat sebelumnya) dan dibuat
pendek, supaya sedikit yang bisa salah. Kegagalan yang datang dari
input, jenis yang paling umum, adalah yang mudah: beri fungsinya input
yang salah, dan periksa apa yang dikatakannya.

## Jalankan test di bawah AddressSanitizer

Setiap perintah test di bab ini memakai `-g -fsanitize=address`.
Pemeriksaan hanya melihat apa yang di-return kode; AddressSanitizer
melihat apa yang dilakukannya dengan memori. Sebagian bug memberi
jawaban yang benar dan tetap membaca melewati array, memakai memori
yang sudah dibebaskan, atau bocor.

Hapus baris `free(s->values);` dari `stack_free` di `stack.c` dan
jalankan test-nya lagi:

```bash
./test-stack
```

Output:

    All 26 checks passed.

    =================================================================
    ==305523==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 4096 byte(s) in 1 object(s) allocated from:
        #0 0x74cb3952a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x58d28aa08184 in grow exercises/39/04-test-stack/stack.c:40
        #2 0x58d28aa08278 in stack_push exercises/39/04-test-stack/stack.c:51
        #3 0x58d28aa07d96 in test_many_values exercises/39/04-test-stack/test_stack.c:72
        #4 0x58d28aa07fb3 in main exercises/39/04-test-stack/test_stack.c:99
        ...
    SUMMARY: AddressSanitizer: 4128 byte(s) leaked in 3 allocation(s).

```bash
echo $?
```

Output:

    1

Setiap pemeriksaan lolos: stack memberi nilai yang benar. Laporan leak
mengatakan sebaliknya, dan exit status-nya 1 (Bab 30), jadi jalan ini
dihitung gagal walaupun baris ringkasannya terlihat bagus. 4096 byte
adalah blok berisi 1024 `int` dari `test_many_values`; dua leak
lainnya adalah blok yang lebih kecil dari test-test lain.

Karena itulah aturannya: **setiap jalan test dilakukan di bawah
AddressSanitizer**, dan sebuah jalan dianggap lolos hanya dengan semua
pemeriksaan lolos, tanpa laporan, dan exit status 0. Kembalikan
barisnya.

## Men-test program dari luar

Beberapa hal hanya dilakukan oleh seluruh program: membaca `stdin`,
output yang persis, pesan dan exit status. Untuk men-test semua itu,
jalankan program dengan file input dan bandingkan apa yang dicetaknya
dengan file yang berisi output yang diharapkan. `exercises/39/05-sum/`
berisi program kecil, `sum`, yang menjumlahkan satu bilangan bulat per
baris:

```c
// Chapter 39 example: sum, the program that run-tests.sh tests from the
// outside. It reads one whole number per line from stdin, skips empty
// lines, and prints the sum. A line that is not a whole number stops it
// with a message on stderr and exit status 1.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sum exercises/39/05-sum/main.c exercises/39/05-sum/parse.c
// Run:     ./sum < exercises/39/05-sum/tests/simple-input.txt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parse.h"

int main(void) {
    char line[50] = "";
    int line_number = 0;
    long long sum = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        int number = 0;
        if (!parse_int(line, &number)) {
            fprintf(stderr, "sum: line %d: not a whole number: [%s]\n", line_number, line);
            return EXIT_FAILURE;
        }
        sum += number;
    }

    printf("%lld\n", sum);
    return EXIT_SUCCESS;
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o sum exercises/39/05-sum/main.c exercises/39/05-sum/parse.c
printf '5\n7\n' | ./sum
```

Output:

    12

Folder `tests/` berisi pasangan file: `NAME-input.txt` diberikan ke
program, dan `NAME-expected.txt` adalah apa yang harus dicetaknya.
Baris terakhir setiap file expected adalah exit status-nya:

```bash
cat exercises/39/05-sum/tests/bad-line-input.txt
```

Output:

    5
    7
    seven
    9

```bash
cat exercises/39/05-sum/tests/bad-line-expected.txt
```

Output:

    sum: line 3: not a whole number: [seven]
    exit status 1

Kasus-kasusnya mengikuti daftar tadi: `simple`, `empty` (file kosong,
jumlah 0), `blank-lines`, `bad-line`, `large` (dua kali `INT_MAX`,
yang hanya muat karena `sum` bertipe `long long`), dan `crlf` (file
dengan akhir baris Windows).

Script bash pendek menjalankan semuanya. Ini
`exercises/39/05-sum/run-tests.sh`:

```bash
#!/bin/bash
# Chapter 39 example: end-to-end tests for ./sum. For every
# tests/NAME-input.txt it runs ./sum with that file as input, and
# compares everything the program printed, plus its exit status, with
# tests/NAME-expected.txt.
# Run from ~/c-work, after compiling ./sum:
#   bash exercises/39/05-sum/run-tests.sh

tests="$(dirname "$0")/tests"
failed=0

for input in "$tests"/*-input.txt; do
    name=$(basename "$input" -input.txt)
    { ./sum < "$input" 2>&1; echo "exit status $?"; } > actual.txt
    if diff "$tests/$name-expected.txt" actual.txt; then
        echo "pass: $name"
    else
        echo "FAIL: $name"
        failed=$((failed + 1))
    fi
done
rm -f actual.txt

if [ "$failed" -gt 0 ]; then
    echo "$failed test(s) failed."
    exit 1
fi
echo "All tests passed."
```

```bash
bash exercises/39/05-sum/run-tests.sh
```

Output:

    pass: bad-line
    pass: blank-lines
    pass: crlf
    pass: empty
    pass: large
    pass: simple
    All tests passed.

Bash adalah bahasa tersendiri; ini bagian-bagian yang dipakai
script-nya:

- **`$(dirname "$0")`**: `$0` adalah path yang dipakai untuk
  menjalankan script, dan `dirname` menghapus nama file darinya, jadi
  `tests` adalah folder `tests/` di sebelah script, dari mana pun kamu
  menjalankannya.
- **`for input in "$tests"/*-input.txt; do ... done`** menjalankan
  badannya sekali untuk setiap file yang cocok, dalam urutan abjad.
- **`basename "$input" -input.txt`** menghapus folder dan akhirannya:
  `.../tests/bad-line-input.txt` menjadi `bad-line`.
- **`{ ./sum < "$input" 2>&1; echo "exit status $?"; } > actual.txt`**
  menjalankan `sum` dengan file itu sebagai input-nya. `2>&1` mengirim
  `stderr` ke tempat yang sama dengan `stdout`, jadi pesannya ikut
  dibandingkan. Lalu `echo` menambahkan exit status-nya. Kurung
  kurawal mengelompokkan kedua perintah, supaya output keduanya masuk
  ke `actual.txt`.
- **`diff expected actual.txt`** tidak mencetak apa-apa dan berhasil
  kalau kedua file sama. Kalau tidak, ia mencetak baris-baris yang
  berbeda dan gagal, dan `if`-nya mengambil cabang `else`.
- **`failed=$((failed + 1))`** adalah aritmetika di bash. Di akhir,
  script itu sendiri keluar dengan 1 kalau ada test yang gagal, jadi
  bisa dipakai di rangkaian `&&` dan oleh `make`.

`.sh` adalah akhiran yang biasa untuk script shell. `bash file.sh`
menjalankannya; Bab 40 menunjukkan cara menjalankannya dari
`Makefile`.

### Kalau test gagal

Jadikan `sum` sebuah `int` di `main.c` (dan cetak dengan `%d`),
compile, lalu jalankan test-nya:

```bash
bash exercises/39/05-sum/run-tests.sh
```

Output:

    pass: bad-line
    pass: blank-lines
    pass: crlf
    pass: empty
    1c1
    < 4294967294
    ---
    > -2
    FAIL: large
    pass: simple
    1 test(s) failed.

`diff` dibaca sebagai instruksi untuk mengubah file pertama menjadi
file kedua: `1c1` berarti "baris 1 berubah menjadi baris 1". Baris
dengan `<` berasal dari file expected, baris dengan `>` dari output
sebenarnya. Program mencetak -2, jumlah dua `INT_MAX` setelah overflow
di `int`.

::: note
Tulis setiap file expected dengan tangan, dari apa yang **seharusnya**
dicetak program. Menyalin output program saat ini ke file expected
hanya merekam apa yang dilakukannya sekarang, termasuk bug-nya.
:::

Satu detail lagi: kalau `stdout` dikirim ke file, ia menunggu di buffer
sampai program berakhir (Bab 36), sedangkan `stderr` langsung ditulis.
Program yang mencetak hasil dan pesan error menghasilkannya di
`actual.txt` dalam urutan yang berbeda dari di terminal: semua baris
error lebih dulu. `sum` berhenti di error pertama dan tidak mencetak
apa-apa lagi, jadi di sini tidak masalah; Soal PR 4 bertemu dengannya.

## Menulis test lebih dulu

Sejauh ini test ditulis untuk kode yang sudah ada. Cara sebaliknya
juga bisa: tulis test lebih dulu, dari daftar kasus, baru fungsinya.
Menulis kasusnya lebih dulu membuatmu memutuskan apa yang harus
dilakukan fungsi di setiap situasi sebelum kamu sibuk dengan caranya.

Fungsinya: `count_words`, yang menghitung kata yang dipisahkan satu
spasi atau lebih. Kasus-kasusnya, sebelum ada kode:

| Teks | Kata | Kenapa |
|---|---|---|
| `""` | 0 | kosong |
| `"hello"` | 1 | satu kata |
| `"hello world"` | 2 | kasus normal |
| `"a b c d"` | 4 | kata satu huruf |
| `"   "` | 0 | hanya spasi |
| `"  hello"` | 1 | spasi di depan |
| `"hello  "` | 1 | spasi di belakang |
| `"one   two"` | 2 | beberapa spasi di antaranya |

Setiap baris menjadi sebuah `CHECK`. Versi pertama fungsinya adalah
yang paling jelas: hitung spasinya, tambah satu.

```c
size_t count_words(const char *text) {
    size_t count = 1;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            count++;
        }
    }
    return count;
}
```

```bash
./test-first
```

Output:

    exercises/39/06-test-first.c:38: check failed: count_words("") == 0
    exercises/39/06-test-first.c:42: check failed: count_words("   ") == 0
    exercises/39/06-test-first.c:43: check failed: count_words("  hello") == 1
    exercises/39/06-test-first.c:44: check failed: count_words("hello  ") == 1
    exercises/39/06-test-first.c:45: check failed: count_words("one   two") == 2
    5 of 8 checks failed.

Versi itu lolos tiga kasus normal, yaitu yang akan dipakai kalau
mencoba cepat dengan tangan, dan gagal di setiap kasus tepi. Menghitung
spasi adalah ide yang salah: sebuah kata dimulai di tempat bukan-spasi
mengikuti spasi, atau di awal. Versi kedua mencatat apakah ia sedang
di dalam kata, dan menghitung saat-saat ia memasuki kata. Ini fungsi
di `exercises/39/06-test-first.c`:

```c
size_t count_words(const char *text) {
    size_t count = 0;
    bool in_word = false;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            count++;
        }
    }
    return count;
}
```

```bash
./test-first
```

Output:

    All 8 checks passed.

(Nomor baris di jalan pertama milik versi pertama file itu.) Test-nya
tetap sama sementara fungsinya berubah; test itulah yang mengatakan
bahwa versi kedua sudah selesai.

## Kode yang mudah di-test

Sebagian kode mudah di-test, dan sebagian hampir tidak bisa.
Perbedaannya ada di cara kode itu dipecah:

- **Fungsi yang me-return hasilnya** bisa diperiksa dengan satu
  `CHECK`. Fungsi yang mencetak hasilnya hanya bisa di-test dari luar,
  dengan membandingkan output.
- **Pisahkan membaca dan memutuskan.** `parse_int` menerima string,
  bukan `FILE *`, jadi test bisa memberinya teks apa saja tanpa file.
  `sum` membaca di `main`, dan memutuskan di `parse_int`.
- **Modul dengan header** bisa di-test tanpa programnya: file test
  menggantikan `main.c`.
- **Fungsi yang melaporkan kegagalan** (Bab 38) bisa di-test untuk
  kegagalannya: `CHECK(!stack_pop(s, &value))`. Fungsi yang mencetak
  pesan lalu memanggil `exit` tidak bisa.

Kalau sebuah fungsi sulit di-test, itu sering tanda bahwa ia
mengerjakan dua tugas, dan memecahnya membuat kode dan test-nya
sama-sama lebih sederhana.

## PR

File PR ada di `exercises/39/homework/`. Setiap starter bisa
di-compile dan dijalankan. Compile setiap program test dengan
`-g -fsanitize=address`, seperti di baris Compile-nya.

::: homework
### Soal 1 — Test clamp

Buka `exercises/39/homework/01-test-clamp.c`. `clamp` sudah jadi dan
`test_clamp` punya satu pemeriksaan. Tambahkan pemeriksaan untuk nilai
di bawah dan di atas rentang, kedua tepinya, rentang di mana `low` dan
`high` sama, dan rentang negatif. Lalu rusak `clamp` dengan sengaja
dan lihat pemeriksaan mana yang menangkapnya:

    All 7 checks passed.

### Soal 2 — Temukan bug-nya dengan test

Folder: `exercises/39/homework/02-trim/`. `text_trim` menghapus spasi
di kedua ujung string, di tempat. Ia lolos satu test di `test_text.c`
dan tetap punya bug. Tambahkan pemeriksaan untuk setiap kasus tepi
(kosong, hanya spasi, tanpa spasi, satu karakter, spasi di tengah),
jalankan di bawah AddressSanitizer, dan perbaiki `text.c` sampai setiap
pemeriksaan lolos dan jalannya bersih.

### Soal 3 — Test list-nya

Folder: `exercises/39/homework/03-test-list/`. `int_list` dari Bab 32
sekarang menjadi modul, dengan `list_get` yang baru. Tulis
`test_int_list.c`: list baru kosong, satu nilai, 100 nilai, indeks yang
salah membiarkan nilainya, dan list yang sudah dibebaskan bisa dipakai
lagi. Lalu rusak modulnya dengan sengaja dan lihat pemeriksaan mana
yang menangkapnya.

### Soal 4 — Test end-to-end untuk grades

Folder: `exercises/39/homework/04-grades-tests/`. `grades.c` adalah
solusi PR 38 Soal 4, dan `run-tests.sh` menjalankannya untuk setiap
kasus di `tests/`. Ada satu kasus. Tambahkan kasus untuk input kosong,
setiap batas nilai, baris yang salah, dan campuran baris benar dan
salah, dengan file expected yang ditulis dengan tangan dari aturannya:

```bash
bash exercises/39/homework/04-grades-tests/run-tests.sh
```

Output:

    pass: bad-lines
    pass: basic
    pass: boundaries
    pass: empty
    pass: mixed
    All tests passed.

### Tantangan — Test lebih dulu

Buka `exercises/39/homework/05-parse-time.c`. `parse_time` mengubah
waktu yang ditulis `HH:MM` menjadi menit sejak tengah malam. Starter-nya
punya versi pertama yang hanya memeriksa panjangnya. Tulis test-nya
lebih dulu, untuk waktu yang harus berhasil dan teks yang harus gagal,
jalankan terhadap versi pertama, lalu selesaikan `parse_time` sampai
semuanya lolos.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](39-testing-solutions.html).
