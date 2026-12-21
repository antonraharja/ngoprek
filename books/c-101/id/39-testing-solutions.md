# 39. Testing kode C — Solusi PR

File solusi ada di `exercises/39/homework/solutions/`. Setiap program
test di bawah di-compile dengan `-g -fsanitize=address`, dan setiap
jalan berakhir tanpa laporan kecuali ada laporan yang ditampilkan.

## Soal 1 — Test clamp

**Soal.** Tulis pemeriksaan untuk fungsi yang sudah jadi, lalu lihat
mana yang menangkap versi yang rusak.

**Cara berpikir.** Telusuri daftar jenis kasus dari bab. `clamp` punya
dua perbandingan, `x < low` dan `x > high`, jadi ada tiga wilayah (di
bawah, di dalam, di atas) dan dua tepi di mana sebuah perbandingan
berubah jawabannya. Satu pemeriksaan per wilayah, satu per tepi, dan
dua rentang yang tidak biasa: `low` sama dengan `high`, dan angka
negatif. Komentar di setiap pemeriksaan mengatakan kasus yang mana.

**Solusi yang dikerjakan.**

```c
static void test_clamp(void) {
    CHECK(clamp(5, 0, 10) == 5);        // inside
    CHECK(clamp(-3, 0, 10) == 0);       // below
    CHECK(clamp(42, 0, 10) == 10);      // above
    CHECK(clamp(0, 0, 10) == 0);        // on the lower edge
    CHECK(clamp(10, 0, 10) == 10);      // on the upper edge
    CHECK(clamp(9, 3, 3) == 3);         // low and high the same
    CHECK(clamp(-50, -20, -10) == -20); // negative range
}
```

```bash
./test-clamp
```

Output:

    All 7 checks passed.

**Merusaknya.** Perubahan yang disarankan, `x < low` menjadi
`x <= low`, memberi:

```bash
./test-clamp
```

Output:

    All 7 checks passed.

Tidak ada pemeriksaan yang gagal, dan memang tidak bisa: ketika `x`
sama dengan `low`, me-return `low` dan me-return `x` adalah nilai yang
sama. Perubahan itu tidak mengubah apa yang dilakukan fungsinya, jadi
tidak ada yang bisa ditangkap. Hal yang sama berlaku untuk `x > high`
menjadi `x >= high`. Perubahan yang benar-benar merusaknya, me-return
`low` alih-alih `high` di `if` kedua:

```bash
./test-clamp
```

Output:

    exercises/39/homework/01-test-clamp.c:46: check failed: clamp(42, 0, 10) == 10
    1 of 7 checks failed.

Test memeriksa apa yang dilakukan fungsi, bukan bagaimana ia ditulis.
Kalau sebuah perubahan kode lolos setiap test, entah perubahan itu
tidak mengubah apa pun yang penting, atau ada kasus yang kurang;
memutuskan yang mana adalah bagian dari pekerjaannya.

**Kesalahan umum.**

- Hanya nilai "bagus" seperti 5 di dalam 0 sampai 10. Tepi adalah
  tempat tertukarnya `<` dan `<=`.
- `CHECK(clamp(42, 0, 10))`: itu hanya memeriksa bahwa hasilnya bukan
  0. Pemeriksaan butuh nilai yang diharapkan.

## Soal 2 — Temukan bug-nya dengan test

**Soal.** Tambahkan test kasus tepi sampai salah satunya menemukan
bug-nya, lalu perbaiki modulnya.

**Cara berpikir.** Setiap kasus butuh array-nya sendiri, karena
`text_trim` mengubah string di tempat, dan berupa array `char` (bukan
string literal, yang tidak boleh diubah: Bab 28). Lalu tambahkan
kasusnya satu per satu. String kosong langsung menghentikan program:

```bash
./test-text
```

Output:

    =================================================================
    ==299196==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x7052f2ff005f at pc 0x60613b086bc9 bp 0x7ffea0b6fd70 sp 0x7ffea0b6fd60
    READ of size 1 at 0x7052f2ff005f thread T0
        #0 0x60613b086bc8 in text_trim exercises/39/homework/02-trim/text.c:15
        #1 0x60613b086583 in test_trim exercises/39/homework/02-trim/test_text.c:25
        #2 0x60613b086aba in main exercises/39/homework/02-trim/test_text.c:50
        #3 0x7452f4e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7452f4e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x60613b086224 in _start (/home/budi/c-work/test-text+0x2224) (BuildId: 5fb85a01fec6e7ab75a4f9af5f93fa5e1c78a5ab)

    Address 0x7052f2ff005f is located in stack of thread T0 at offset 95 in frame
        #0 0x60613b0862f8 in test_trim exercises/39/homework/02-trim/test_text.c:19

      This frame has 7 object(s):
        [32, 52) 'both' (line 20)
        [96, 116) 'empty' (line 24) <== Memory access at offset 95 underflows this variable
        [160, 180) 'spaces' (line 28)
        [224, 244) 'none' (line 32)
        [288, 308) 'one' (line 36)
        [352, 372) 'one_padded' (line 40)
        [416, 436) 'inside' (line 44)
    ...
    SUMMARY: AddressSanitizer: stack-buffer-overflow exercises/39/homework/02-trim/text.c:15 in text_trim

Baca seperti di Bab 30: pembacaan 1 byte, di `text_trim` baris 15
(`while (s[end] == ' ')`), satu byte **sebelum** array `empty`
("underflows this variable"). Untuk `""`, `strlen(s) - 1` bukan -1:
`size_t` tidak bisa negatif, jadi ia berputar menjadi `size_t` terbesar,
dan `s[end]` jatuh satu byte sebelum `s`. String yang hanya berisi
spasi salah dengan cara yang sama: `end` berjalan turun melewati
indeks 0.

Tanpa AddressSanitizer, program mungkin mencetak `All 7 checks
passed.`, crash, atau menggagalkan pemeriksaan lain, tergantung apa
yang ada sebelum array itu. Karena itulah test-nya dijalankan di
bawahnya.

Perbaikannya menjaga `end` satu **lewat** karakter terakhir yang
tetap. Dengan begitu 0 adalah nilai yang sah, dan loop-nya memeriksa
`end > start` sebelum membaca `s[end - 1]`:

```c
// Homework 39, problem 2 -- solution.
//
// end is now one past the last character that stays, so it can be 0,
// and the loop checks end > start before looking at s[end - 1]. For ""
// and "   " the old code started at strlen(s) - 1, which for an empty
// string is not -1 but the largest size_t, and read far outside s.

#include <string.h>

#include "text.h"

void text_trim(char *s) {
    size_t start = 0;
    while (s[start] == ' ') {
        start++;
    }

    size_t end = strlen(s);             // one past the last character
    while (end > start && s[end - 1] == ' ') {
        end--;
    }

    size_t length = end - start;
    for (size_t i = 0; i < length; i++) {
        s[i] = s[start + i];
    }
    s[length] = '\0';
}
```

**Solusi yang dikerjakan.** Test-nya:

```c
// Homework 39, problem 2 -- solution: the tests.
//
// Each case gets its own array, because text_trim changes it. The empty
// string and the string of only spaces are the two that found the bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-text exercises/39/homework/solutions/02-trim/test_text.c exercises/39/homework/solutions/02-trim/text.c exercises/39/homework/solutions/02-trim/check.c
// Run:     ./test-text

#include <string.h>

#include "check.h"
#include "text.h"

static void test_trim(void) {
    char both[20] = "  hi  ";
    text_trim(both);
    CHECK(strcmp(both, "hi") == 0);

    char empty[20] = "";
    text_trim(empty);
    CHECK(strcmp(empty, "") == 0);

    char spaces[20] = "   ";
    text_trim(spaces);
    CHECK(strcmp(spaces, "") == 0);

    char none[20] = "hello";
    text_trim(none);
    CHECK(strcmp(none, "hello") == 0);

    char one[20] = "x";
    text_trim(one);
    CHECK(strcmp(one, "x") == 0);

    char one_padded[20] = " x ";
    text_trim(one_padded);
    CHECK(strcmp(one_padded, "x") == 0);

    char inside[20] = "  a  b  ";
    text_trim(inside);
    CHECK(strcmp(inside, "a  b") == 0);
}

int main(void) {
    test_trim();
    return check_summary();
}
```

```bash
./test-text
```

Output:

    All 7 checks passed.

**Kesalahan umum.**

- `char *s = "  hi  "; text_trim(s);`: literal-nya tidak boleh diubah,
  dan program crash karena alasan yang tidak ada hubungannya dengan
  bug-nya.
- Memakai satu array untuk semua kasus. Sebuah kasus lalu dimulai dari
  apa yang ditinggalkan kasus sebelumnya, dan kegagalannya sulit
  dibaca.
- Hanya memperbaiki string kosong dengan `if (s[0] == '\0') return;`.
  String yang hanya berisi spasi tetap gagal; pemeriksaan `end > start`
  mencakup keduanya.

## Soal 3 — Test list-nya

**Soal.** Test untuk modul yang tidak kamu tulis, hanya dari
header-nya.

**Cara berpikir.** Komentar di header adalah janjinya: apa yang
dilakukan setiap fungsi, dan apa yang dilakukannya saat gagal. Setiap
fungsi test mencakup satu janji, membuat list-nya sendiri dan
membebaskannya. `struct int_list` publik, jadi test boleh membaca
`count`, `capacity` dan `data` langsung; test untuk modul yang opaque
hanya akan memakai fungsinya.

Untuk 100 nilai, satu `CHECK` per nilai akan mencetak 100 baris kalau
ada yang rusak. Loop-nya mengumpulkan satu `bool`, seperti yang
dilakukan `test_stack.c`.

**Solusi yang dikerjakan.**

```c
// Homework 39, problem 3 -- solution: the tests.
//
// Every test makes its own list and frees it at the end, so the tests
// do not depend on each other, and AddressSanitizer's leak check covers
// each one. The loops over many values collect one bool, so that a
// broken module gives one failed check instead of a hundred.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-int-list exercises/39/homework/solutions/03-test-list/test_int_list.c exercises/39/homework/solutions/03-test-list/int_list.c exercises/39/homework/solutions/03-test-list/check.c
// Run:     ./test-int-list

#include <stdbool.h>
#include <stddef.h>

#include "check.h"
#include "int_list.h"

static void test_new_list_is_empty(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list.count == 0);
    int value = 0;
    CHECK(!list_get(&list, 0, &value));
    list_free(&list);
}

static void test_one_value(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 42));
    CHECK(list.count == 1);
    int value = 0;
    CHECK(list_get(&list, 0, &value) && value == 42);
    CHECK(!list_get(&list, 1, &value));
    list_free(&list);
}

static void test_many_values(void) {
    struct int_list list;
    list_init(&list);
    bool all_appended = true;
    for (int i = 0; i < 100; i++) {
        if (!list_append(&list, i * i)) {
            all_appended = false;
        }
    }
    CHECK(all_appended);
    CHECK(list.count == 100);
    CHECK(list.capacity >= list.count);

    bool all_right = true;
    int value = 0;
    for (int i = 0; i < 100; i++) {
        if (!list_get(&list, (size_t) i, &value) || value != i * i) {
            all_right = false;
        }
    }
    CHECK(all_right);
    list_free(&list);
}

static void test_bad_index(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 1));
    CHECK(list_append(&list, 2));
    int value = 99;
    CHECK(!list_get(&list, 2, &value));             // index == count
    CHECK(!list_get(&list, 1000000, &value));
    CHECK(value == 99);                             // left alone
    list_free(&list);
}

static void test_free_and_reuse(void) {
    struct int_list list;
    list_init(&list);
    CHECK(list_append(&list, 5));
    list_free(&list);
    CHECK(list.count == 0);
    CHECK(list.data == NULL);

    CHECK(list_append(&list, 6));                   // usable again
    int value = 0;
    CHECK(list_get(&list, 0, &value) && value == 6);
    list_free(&list);
}

int main(void) {
    test_new_list_is_empty();
    test_one_value();
    test_many_values();
    test_bad_index();
    test_free_and_reuse();
    return check_summary();
}
```

```bash
./test-int-list
```

Output:

    All 20 checks passed.

**Merusaknya.** Memulai `capacity` dari 1, bukan 4:

```bash
./test-int-list
```

Output:

    All 20 checks passed.

List-nya lebih sering membesar, tapi menyimpan nilai yang sama; hanya
`capacity >= count` yang melihat capacity, dan itu tetap benar. Seperti
di Soal 1, perubahan yang tidak mengubah perilaku tidak bisa
menggagalkan test. Lupa `list->count++` di `list_append`:

```bash
./test-int-list
```

Output:

    exercises/39/homework/03-test-list/test_int_list.c:38: check failed: list.count == 1
    exercises/39/homework/03-test-list/test_int_list.c:40: check failed: list_get(&list, 0, &value) && value == 42
    exercises/39/homework/03-test-list/test_int_list.c:55: check failed: list.count == 100
    exercises/39/homework/03-test-list/test_int_list.c:65: check failed: all_right
    exercises/39/homework/03-test-list/test_int_list.c:91: check failed: list_get(&list, 0, &value) && value == 6
    5 of 20 checks failed.

**Kesalahan umum.**

- Men-test `list.capacity == 128` setelah 100 append. Itu men-test cara
  list membesar hari ini, bukan apa yang dijanjikannya, dan gagal
  begitu aturan pertumbuhannya berubah.
- Tidak men-test bahwa list yang sudah dibebaskan bisa dipakai lagi.
  `list_free` menjanjikannya ("The list can be used again
  afterwards"), dan bagian itulah yang rusak kalau `list_free` lupa
  memanggil `list_init`.
- Test yang tidak membebaskan apa-apa. Laporan leak-nya lalu
  menyembunyikan leak sungguhan di modul di antara leak milik test.

## Soal 4 — Test end-to-end untuk grades

**Soal.** Tulis file input dan expected untuk sebuah program, dari
aturannya.

**Cara berpikir.** Aturannya: 90 ke atas A, 80 B, 70 C, 60 D, di bawah
itu F; baris yang bukan bilangan bulat dari 0 sampai 100 mendapat pesan
dengan nomor barisnya dan program berlanjut; exit status-nya 1 kalau
ada baris yang salah. Setiap kasus men-test salah satu aturan itu:

| Kasus | Input | Men-test |
|---|---|---|
| `empty` | tidak ada | tanpa output, status 0 |
| `boundaries` | 100, 90, 89, 80, 79, 70, 69, 60, 59, 0 | kedua sisi setiap batas nilai |
| `bad-lines` | `ninety`, 101, -1, 7.5, baris kosong | setiap jenis baris salah, status 1 |
| `mixed` | 88, `abc`, 92 | program berlanjut setelah baris yang salah |

File expected ditulis dari aturannya, sebelum dijalankan. Untuk
`mixed`, percobaan pertama mengikuti urutan input:

    88 B
    grades: line 2: not a score from 0 to 100: [abc]
    92 A
    exit status 1

dan test-nya gagal:

```bash
bash exercises/39/homework/04-grades-tests/run-tests.sh
```

Output:

    pass: bad-lines
    pass: basic
    pass: boundaries
    pass: empty
    1d0
    < 88 B
    2a2
    > 88 B
    FAIL: mixed
    1 test(s) failed.

Programnya benar; harapannya yang salah. Ke file, `stdout` menunggu di
buffer-nya sampai program berakhir, dan `stderr` langsung ditulis,
jadi pesannya datang lebih dulu. File expected harus mengatakan itu.

**Solusi yang dikerjakan.** File-file di
`exercises/39/homework/solutions/04-grades-tests/tests/`, misalnya
`mixed-expected.txt`:

    grades: line 2: not a score from 0 to 100: [abc]
    88 B
    92 A
    exit status 1

dan `bad-lines-expected.txt`:

Output:

    grades: line 1: not a score from 0 to 100: [ninety]
    grades: line 2: not a score from 0 to 100: [101]
    grades: line 3: not a score from 0 to 100: [-1]
    grades: line 4: not a score from 0 to 100: [7.5]
    grades: line 5: not a score from 0 to 100: []
    exit status 1

```bash
bash exercises/39/homework/solutions/04-grades-tests/run-tests.sh
```

Output:

    pass: bad-lines
    pass: basic
    pass: boundaries
    pass: empty
    pass: mixed
    All tests passed.

**Kesalahan umum.**

- Menjalankan program dan menyalin output-nya ke file expected.
  Test-nya lalu lolos dengan sendirinya, dan tidak men-test apa-apa.
- Hanya men-test 95, 85, 75: batas 90/89 adalah tempat `>` yang
  seharusnya `>=` terlihat.
- Tidak menyertakan exit status. Program yang mencetak pesan yang
  benar tapi me-return 0 akan lolos.

## Tantangan — Test lebih dulu

**Soal.** Tentukan aturan `parse_time` sebagai pemeriksaan, lalu tulis
fungsinya.

**Cara berpikir.** Aturannya, satu per pemeriksaan: tepat lima
karakter, digit di posisi 0, 1, 3 dan 4, titik dua di posisi 2, jam
sampai 23, menit sampai 59, dan `*minutes` tidak berubah saat gagal.
Setiap aturan mendapat teks yang hanya melanggar aturan itu: `7:30`
(panjang), `ab:cd` (digit), `07-30` (titik dua), `24:00` (jam),
`12:60` (menit). Waktu yang benar mencakup kedua ujung hari, `00:00`
dan `23:59`.

Terhadap versi pertama, yang hanya memeriksa panjangnya:

```bash
./parse-time
```

Output:

    exercises/39/homework/05-parse-time.c:52: check failed: parse_time("07:30", &m) && m == 450
    exercises/39/homework/05-parse-time.c:53: check failed: parse_time("12:05", &m) && m == 725
    exercises/39/homework/05-parse-time.c:54: check failed: parse_time("23:59", &m) && m == 1439
    exercises/39/homework/05-parse-time.c:56: check failed: !parse_time("24:00", &m)
    exercises/39/homework/05-parse-time.c:57: check failed: !parse_time("12:60", &m)
    exercises/39/homework/05-parse-time.c:60: check failed: !parse_time("07-30", &m)
    exercises/39/homework/05-parse-time.c:61: check failed: !parse_time("ab:cd", &m)
    exercises/39/homework/05-parse-time.c:64: check failed: !parse_time("+7:30", &m)
    exercises/39/homework/05-parse-time.c:67: check failed: !parse_time("99:99", &m)
    exercises/39/homework/05-parse-time.c:68: check failed: m == 99
    10 of 15 checks failed.

Empat dari lima yang lolos adalah teks dengan panjang yang salah,
satu-satunya hal yang diperiksa versi pertama. Yang kelima, `00:00`,
lolos karena kebetulan: versi pertama selalu menyimpan 0. Kegagalannya
sekarang menjadi daftar pekerjaan.

`parse_int` tidak cocok di sini: ia menerima `+7` dan ` 7`, yang bukan
dua digit. Fungsinya memeriksa bentuknya karakter demi karakter dengan
`isdigit` (Bab 13), dan baru menghitung kalau bentuknya benar.

**Solusi yang dikerjakan.**

```c
// Homework 39, challenge -- solution.
//
// The tests came first, so the rules are written down as checks before
// any code: the length, a digit in each of the four places, the colon,
// and both ranges. parse_time checks the form before it computes
// anything, and stores into *minutes only at the very end, so a text
// that fails leaves it alone. parse_int is not used: it would accept
// "+7" and " 7", which are not two digits.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// Converts a time written HH:MM to minutes since midnight and stores it
// in *minutes. Returns false, and leaves *minutes unchanged, when text
// is not exactly two digits, a colon and two digits, or the hours are
// above 23 or the minutes above 59.
bool parse_time(const char *text, int *minutes) {
    if (strlen(text) != 5 || text[2] != ':') {
        return false;
    }
    const size_t digit_places[4] = {0, 1, 3, 4};
    for (size_t i = 0; i < 4; i++) {
        bool is_digit = isdigit(text[digit_places[i]]);
        if (!is_digit) {
            return false;
        }
    }

    int hours = (text[0] - '0') * 10 + (text[1] - '0');
    int mins = (text[3] - '0') * 10 + (text[4] - '0');
    if (hours > 23 || mins > 59) {
        return false;
    }
    *minutes = hours * 60 + mins;
    return true;
}

static void test_parse_time(void) {
    int m = 0;
    CHECK(parse_time("00:00", &m) && m == 0);       // first minute
    CHECK(parse_time("07:30", &m) && m == 450);
    CHECK(parse_time("12:05", &m) && m == 725);
    CHECK(parse_time("23:59", &m) && m == 1439);    // last minute

    CHECK(!parse_time("24:00", &m));                // hours too large
    CHECK(!parse_time("12:60", &m));                // minutes too large
    CHECK(!parse_time("7:30", &m));                 // one digit for hours
    CHECK(!parse_time("07:3", &m));                 // one digit for minutes
    CHECK(!parse_time("07-30", &m));                // no colon
    CHECK(!parse_time("ab:cd", &m));                // no digits
    CHECK(!parse_time("", &m));                     // empty
    CHECK(!parse_time("07:30 ", &m));               // something after
    CHECK(!parse_time("+7:30", &m));                // a sign is not a digit

    m = 99;
    CHECK(!parse_time("99:99", &m));
    CHECK(m == 99);                                 // unchanged after a failure
}

int main(void) {
    test_parse_time();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
```

```bash
./parse-time
```

Output:

    All 15 checks passed.

**Kesalahan umum.**

- `sscanf(text, "%d:%d", &h, &m) == 2`. Itu menerima `7:30`, `07:3`,
  ` 7:30` dan `07:30abc`; masing-masing butuh pemeriksaan sendiri
  sesudahnya.
- Menyimpan ke `*minutes` sebelum pemeriksaan rentang. `99:99` lalu
  mengubah `m`, dan pemeriksaan terakhir gagal.
- Menulis semua kodenya dulu dan test-nya belakangan. Test-nya lalu
  mengikuti apa yang dilakukan kode, dan `+7:30` mudah terlewat.

## Selesai?

Sekarang kamu bisa menulis program test tanpa framework, dengan macro
`CHECK` yang melaporkan file, baris dan kondisi; men-test modul dari
`test_<module>.c`-nya sendiri; memilih kasus di tepi, termasuk jalur
error; menjalankan setiap test di bawah AddressSanitizer; men-test
seluruh program dengan file input dan `diff`; dan menulis test sebelum
kodenya. Bab berikutnya, [Build dengan make](40-building-with-make.html),
mem-build program dan test-nya dengan satu perintah, supaya
menjalankannya tidak pernah terlalu merepotkan.
