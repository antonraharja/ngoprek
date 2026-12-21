# 30. Menemukan bug memori — Solusi PR

File solusi `.c` ada di `exercises/30/homework/solutions/`. Laporan di
bawah berasal dari jalan sungguhan; bagian shadow bytes tidak
ditampilkan, dan alamat serta process ID berbeda di setiap kali jalan.

## Soal 1 — Baca laporannya

**Soal.** Cari tahu dari laporannya apa bug-nya, sebelum mengubah apa
pun, lalu perbaiki.

**Cara berpikir.** Program mencetak angka-angkanya, lalu laporannya:

    Readings: 18 22 19 25 21
    =================================================================
    ==187432==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7b5e61fe0054 at pc 0x5f79a5de833a bp 0x7ffe21054c20 sp 0x7ffe21054c10
    READ of size 4 at 0x7b5e61fe0054 thread T0
        #0 0x5f79a5de8339 in average_of exercises/30/homework/01-average.c:22
        #1 0x5f79a5de8715 in main exercises/30/homework/01-average.c:43
        #2 0x7f2e62c2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f2e62c2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x5f79a5de8204 in _start (/home/budi/c-work/average+0x1204) (BuildId: 0b7997a5bcd8e1e816550f5b37a297debcddcfcc)

    0x7b5e61fe0054 is located 0 bytes after 20-byte region [0x7b5e61fe0040,0x7b5e61fe0054)
    allocated by thread T0 here:
        #0 0x7f2e6312b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5f79a5de857a in main exercises/30/homework/01-average.c:31
        #2 0x7f2e62c2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f2e62c2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x5f79a5de8204 in _start (/home/budi/c-work/average+0x1204) (BuildId: 0b7997a5bcd8e1e816550f5b37a297debcddcfcc)

    SUMMARY: AddressSanitizer: heap-buffer-overflow exercises/30/homework/01-average.c:22 in average_of
    ...
    ==187432==ABORTING

Jawabannya, baris demi baris:

- Jenis: `heap-buffer-overflow`. Sebuah `READ of size 4`: satu `int`.
- Di mana: `average_of`, baris 22, `total += values[i];`, dipanggil
  dari `main` di baris 43.
- Bloknya: dialokasikan di `main` di baris 31, 20 byte, jadi lima
  `int`. Pembacaannya `0 bytes after` blok itu: `int` keenam,
  `values[5]`.

Pembacaan elemen tepat sesudah ujung, di dalam loop, berarti kondisi
loop-nya. `i <= count` berjalan satu kali lebih banyak daripada jumlah
elemennya.

**Solusi yang dikerjakan.**

```c
// Homework 30, problem 1 -- solution.
//
// The report says: heap-buffer-overflow, READ of size 4 (one int), in
// average_of at line 22, 0 bytes after a 20-byte region (5 ints)
// allocated in main. So the loop reads the int right after the last
// one: it runs while i <= count, one round too many. The fix is i < count.

#include <stdio.h>
#include <stdlib.h>

double average_of(const int *values, size_t count) {
    long long total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return (double) total / count;
}

int main(void) {
    const int originals[5] = {18, 22, 19, 25, 21};
    size_t count = 5;

    int *readings = malloc(count * sizeof *readings);
    if (readings == NULL) {
        puts("Not enough memory.");
        return 1;
    }
    printf("Readings:");
    for (size_t i = 0; i < count; i++) {
        readings[i] = originals[i];
        printf(" %d", readings[i]);
    }
    printf("\n");

    printf("Average: %.1f\n", average_of(readings, count));
    free(readings);
    return 0;
}
```

    Readings: 18 22 19 25 21
    Average: 21.0

Tanpa ASan, starter-nya mencetak dua baris yang sama: `int` sesudah
blok itu kebetulan 0. Karena itulah laporannya lebih penting daripada
output-nya.

**Kesalahan umum.**

- Mengubah `malloc(count * sizeof *readings)` menjadi `count + 1`.
  Laporannya hilang, tapi rata-ratanya lalu ikut menghitung apa pun yang
  ada di elemen tambahan itu. Perbaiki yang membaca, bukan bloknya.
- Berhenti di `#0` tanpa melihat `allocated by`. Ukuran bloknya, 20
  byte, yang menunjukkan bahwa pembacaannya tepat satu elemen
  kelewatan.

## Soal 2 — Tambal leak-nya

**Soal.** Buat LeakSanitizer diam dengan menambahkan pemanggilan `free`
yang hilang.

**Cara berpikir.** Laporannya:

    #red #green #blue
    3 tags

    =================================================================
    ==187454==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 18 byte(s) in 3 object(s) allocated from:
        #0 0x709bf2d2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x62f22279f42e in make_tag exercises/30/homework/02-tags.c:35
        #2 0x62f22279f729 in main exercises/30/homework/02-tags.c:70
        #3 0x709bf282a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x709bf282a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x62f22279f2a4 in _start (/home/budi/c-work/tags+0x12a4) (BuildId: 9182e2977d0ccb15c39d5f42647b33dfdaa5049b)

    Direct leak of 15 byte(s) in 3 object(s) allocated from:
        #0 0x709bf2d2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x62f22279f38c in copy_part exercises/30/homework/02-tags.c:22
        #2 0x62f22279f62d in main exercises/30/homework/02-tags.c:57
        #3 0x709bf282a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x709bf282a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x62f22279f2a4 in _start (/home/budi/c-work/tags+0x12a4) (BuildId: 9182e2977d0ccb15c39d5f42647b33dfdaa5049b)

    SUMMARY: AddressSanitizer: 33 byte(s) leaked in 6 allocation(s).

Dua kelompok, masing-masing tiga blok. Yang pertama berasal dari
`make_tag`, dipanggil di loop pencetakan di baris 70: `#red`, `#green`,
`#blue` beserta `'\0'`-nya, 5 + 7 + 6 = 18 byte. Yang kedua dari
`copy_part` di baris 57: kata-katanya, 4 + 6 + 5 = 15 byte. Kata-kata
itu leak langsung, bukan tidak langsung: array `words` yang
menyimpannya adalah array lokal, bukan blok yang bocor, tapi ia
berakhir bersama `main`.

Untuk setiap kelompok, tanyakan siapa pemilik bloknya dan kapan blok
itu tidak dibutuhkan lagi. Sebuah tag dibutuhkan sampai ia dicetak;
kata-katanya sampai akhir `main`.

**Solusi yang dikerjakan.**

```c
// Homework 30, problem 2 -- solution.
//
// LeakSanitizer listed two groups of direct leaks: 3 blocks from
// make_tag (one per tag printed) and 3 blocks from copy_part (the
// words). Each tag is freed right after it is printed, and every word
// is freed at the end, by main, which owns them. The early returns on
// "Not enough memory." free what was taken so far, too.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new string with the first length characters of start, or
// NULL. The caller must free it.
char *copy_part(const char *start, size_t length) {
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, start, length);
    copy[length] = '\0';
    return copy;
}

// Returns a new string "#" followed by word, or NULL. The caller must
// free it.
char *make_tag(const char *word) {
    size_t size = strlen(word) + 2;     // '#', the word, '\0'
    char *tag = malloc(size);
    if (tag == NULL) {
        return NULL;
    }
    snprintf(tag, size, "#%s", word);
    return tag;
}

void free_words(char *words[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(words[i]);
    }
}

int main(void) {
    const char *line = "red,green,blue";
    char *words[10] = {NULL};
    size_t count = 0;

    const char *start = line;
    while (count < 10) {
        const char *comma = strchr(start, ',');
        size_t length = 0;
        if (comma != NULL) {
            length = comma - start;
        } else {
            length = strlen(start);
        }
        words[count] = copy_part(start, length);
        if (words[count] == NULL) {
            puts("Not enough memory.");
            free_words(words, count);
            return 1;
        }
        count++;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }

    for (size_t i = 0; i < count; i++) {
        char *tag = make_tag(words[i]);
        if (tag == NULL) {
            puts("Not enough memory.");
            free_words(words, count);
            return 1;
        }
        if (i > 0) {
            printf(" ");
        }
        printf("%s", tag);
        free(tag);
    }
    printf("\n%zu tags\n", count);

    free_words(words, count);
    return 0;
}
```

    #red #green #blue
    3 tags

dan tidak ada laporan. Jalur "Not enough memory." tidak pernah berjalan
saat test, jadi LeakSanitizer tidak bisa memeriksanya; jalur itu
diperbaiki dengan membaca kodenya. Ketika `copy_part` gagal, sudah ada
`count` kata yang tersimpan, dan `free_words(words, count)` membebaskan
tepat kata-kata itu.

**Kesalahan umum.**

- `free(tag);` sebelum `printf("%s", tag);`. Itu use after free, dan
  ASan langsung melaporkannya.
- Membebaskan kata-katanya di dalam loop pencetakan. Di sini kata-kata
  itu tidak dibutuhkan lagi sesudahnya, tapi perubahan berikutnya yang
  memakainya lagi akan membaca memori yang sudah dibebaskan. Bebaskan
  sebuah daftar di tempat pemiliknya selesai dengannya.
- `free(words);` di akhir. `words` adalah array lokal, bukan blok dari
  `malloc`: GCC memberi warning `'free' called on unallocated object`.

## Soal 3 — Pointer ke blok yang sudah pindah

**Soal.** Cari tahu kenapa pointer ke angka terbesar menjadi rusak, dan
ganti dengan indeks.

**Cara berpikir.** Jalannya berhenti di angka kelima:

    =================================================================
    ==187463==ERROR: AddressSanitizer: heap-use-after-free on address 0x7b3567de0018 at pc 0x6502e04b1694 bp 0x7ffc91024ea0 sp 0x7ffc91024e90
    READ of size 4 at 0x7b3567de0018 thread T0
        #0 0x6502e04b1693 in main exercises/30/homework/03-stale-pointer.c:47
        #1 0x7f1568a2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #2 0x7f1568a2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #3 0x6502e04b1264 in _start (/home/budi/c-work/stale-pointer+0x1264) (BuildId: be3100a7564eb1df22225ddf2eb0b84ef2ef4c68)

    0x7b3567de0018 is located 8 bytes inside of 16-byte region [0x7b3567de0010,0x7b3567de0020)
    freed by thread T0 here:
        #0 0x7f1568f2a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x6502e04b156d in main exercises/30/homework/03-stale-pointer.c:37
        #2 0x7f1568a2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f1568a2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x6502e04b1264 in _start (/home/budi/c-work/stale-pointer+0x1264) (BuildId: be3100a7564eb1df22225ddf2eb0b84ef2ef4c68)

    previously allocated by thread T0 here:
        #0 0x7f1568f2a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x6502e04b156d in main exercises/30/homework/03-stale-pointer.c:37
        #2 0x7f1568a2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f1568a2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x6502e04b1264 in _start (/home/budi/c-work/stale-pointer+0x1264) (BuildId: be3100a7564eb1df22225ddf2eb0b84ef2ef4c68)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/30/homework/03-stale-pointer.c:47 in main
    ...
    ==187463==ABORTING

Bloknya **dibebaskan oleh `realloc`**, di baris 37. Daftar itu punya
kapasitas 4; angka kelima membuatnya membesar menjadi 8, `realloc`
menyalin angka-angkanya ke blok baru dan membebaskan yang lama.
`largest` masih menunjuk ke 42 di blok lama: `8 bytes inside of
16-byte region` adalah elemen ke-2 dari 4. Perbandingan berikutnya,
`value > *largest` di baris 47, membacanya.

Tanpa ASan, `realloc` milik glibc kadang bisa membesarkan blok di
tempatnya, dan memori yang sudah dibebaskan masih menyimpan angka-angka
lama untuk sementara, jadi program biasanya mencetak jawaban yang
benar. `realloc` milik ASan selalu memindahkan bloknya, itu sebabnya
ia menemukan bug ini setiap kali.

Indeks tidak peduli di mana bloknya: `numbers[largest]` selalu membaca
blok yang sekarang.

**Solusi yang dikerjakan.**

```c
// Homework 30, problem 3 -- solution.
//
// The "freed by" section points to realloc: when the list grew from 4
// to 8, realloc moved the numbers to a new block and freed the old one,
// and largest still pointed into the old block. An index stays right
// wherever the block is, so the program keeps the position of the
// largest number instead, and reads numbers[largest] when it needs it.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int *numbers = NULL;
    size_t count = 0;
    size_t capacity = 0;
    size_t largest = 0;
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(numbers);
                return 1;
            }
            numbers = bigger;
            capacity = new_capacity;
        }
        numbers[count] = value;
        if (count == 0 || value > numbers[largest]) {
            largest = count;
        }
        count++;
    }

    if (count == 0) {
        puts("No numbers.");
        return 0;
    }
    printf("%zu numbers, capacity %zu\n", count, capacity);
    printf("Largest: %d (number %zu)\n", numbers[largest], largest + 1);
    free(numbers);
    return 0;
}
```

    7
    3
    42
    5
    8
    1
    9
    6
    2
    9 numbers, capacity 16
    Largest: 42 (number 3)

Baris-baris input ditampilkan seperti diketik, sebelum Ctrl+D.
`count == 0` menggantikan `largest == NULL`: angka pertama selalu yang
terbesar sejauh ini. Posisinya dicetak sebagai `largest + 1`, yang
menggantikan pengurangan pointer `largest - numbers + 1` dan `%td`-nya.

**Kesalahan umum.**

- Memperbarui `largest` sesudah setiap `realloc` dengan
  `largest = numbers + offset;`. Itu berhasil, tapi setiap pointer ke
  dalam blok butuh perhatian yang sama, dan satu pembaruan yang
  terlupa membawa bug-nya kembali.
- Menyimpan **nilai** terbesar di sebuah `int`. Itu memberi nilainya
  tapi tidak posisinya, padahal output-nya membutuhkan posisi.

## Soal 4 — Bug yang tidak dilihat ASan

**Soal.** Total-nya salah tanpa laporan. Temukan bug-nya dengan
compiler.

**Cara berpikir.** Di bawah ASan, jalannya mencetak ketiga baris kata
dengan benar, lalu `Total: -1688338360`. Hitungan per kata benar, jadi
`count_vowels` bekerja dan masalahnya ada di cara total-nya
dijumlahkan. ASan diam karena tidak ada yang dibaca di luar sebuah
variabel. Dengan `-O2`:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -O2 -o quiet-bug exercises/30/homework/04-quiet-bug.c
```

Output:

    exercises/30/homework/04-quiet-bug.c: In function 'main':
    exercises/30/homework/04-quiet-bug.c:35:15: warning: 'total' is used uninitialized [-Wuninitialized]
       35 |         total += vowels;
          |         ~~~~~~^~~~~~~~~
    exercises/30/homework/04-quiet-bug.c:30:9: note: 'total' was declared here
       30 |     int total;
          |         ^~~~~

**Solusi yang dikerjakan.**

```c
// Homework 30, problem 4 -- solution.
//
// total was never given a first value, so the sum started from whatever
// was in its memory. Reading an uninitialised variable is not a memory
// access outside a block, so AddressSanitizer does not report it. GCC
// sees it only with -O2: 'total' is used uninitialized. The fix is to
// start the sum at 0.

#include <stdio.h>
#include <string.h>

int count_vowels(const char *word) {
    int count = 0;
    for (const char *p = word; *p != '\0'; p++) {
        if (strchr("aeiou", *p) != NULL) {
            count++;
        }
    }
    return count;
}

int main(void) {
    const char *words[3] = {"banana", "sky", "queue"};
    int total = 0;

    for (size_t i = 0; i < 3; i++) {
        int vowels = count_vowels(words[i]);
        printf("%s: %d\n", words[i], vowels);
        total += vowels;
    }
    printf("Total: %d\n", total);
    return 0;
}
```

    banana: 3
    sky: 0
    queue: 4
    Total: 7

Starter yang di-compile tanpa ASan mencetak `Total: 7` di mesin ini:
memori `total` kebetulan berisi 0. Dengan ASan, variabel-variabel
`main` ditempatkan dengan cara lain, dan sampahnya terlihat. Bug yang
bergantung pada isi memori sebelumnya bisa bersembunyi di satu build
dan muncul di build lain.

**Kesalahan umum.**

- Mempercayai build yang mencetak 7. Nilai 0 itu kebetulan.
- Mencari bug-nya di `count_vowels`. Baris-baris output-nya benar;
  hanya baris yang memakai `total` yang salah.

## Tantangan — Buat jalannya bersih

**Soal.** Perbaiki empat bug memori, satu laporan setiap kali.

**Cara berpikir.** ASan berhenti di error pertama, jadi setiap kali
jalan menunjukkan satu bug. Keempat jalan dengan input test, dipendekkan
menjadi baris-baris yang penting:

**Jalan 1:**

    ==189118==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x744d3afe0030 at pc 0x65085fc2d631 bp 0x7fffb0d0a5b0 sp 0x7fffb0d0a5a0
    WRITE of size 8 at 0x744d3afe0030 thread T0
        #0 0x65085fc2d630 in main exercises/30/homework/05-sorted-lines.c:94
    ...
    0x744d3afe0034 is located 0 bytes after 4-byte region [0x744d3afe0030,0x744d3afe0034)
    allocated by thread T0 here:
        #0 0x782d3c12a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x65085fc2d5c5 in main exercises/30/homework/05-sorted-lines.c:85

Penulisan 8 byte, sebuah pointer, di baris 94, `lines[count] = line;`,
ke dalam blok 4 byte. Bloknya dibuat di baris 85 untuk kapasitas 4,
jadi seharusnya 4 pointer, 32 byte. `sizeof **lines` adalah ukuran
sebuah `char`, 1: `realloc`-nya harus memakai `sizeof *lines`, ukuran
satu elemen. (Alamat di baris pertama 4 byte sebelum alamat di baris
"located", karena penulisan 8 byte itu mulai di dalam blok dan berakhir
di luarnya.)

**Jalan 2:**

    ==192957==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7ad412de0080 at pc 0x59fa9b087482 bp 0x7ffd21b23370 sp 0x7ffd21b23360
    WRITE of size 1 at 0x7ad412de0080 thread T0
        #0 0x59fa9b087481 in read_line exercises/30/homework/05-sorted-lines.c:57
        #1 0x59fa9b087534 in main exercises/30/homework/05-sorted-lines.c:73
    ...
    0x7ad412de0080 is located 0 bytes after 16-byte region [0x7ad412de0070,0x7ad412de0080)
    allocated by thread T0 here:
        #0 0x7eb413f2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x59fa9b087350 in read_line exercises/30/homework/05-sorted-lines.c:33

Satu `char` ditulis tepat sesudah buffer 16 byte, di baris 57,
`text[length] = '\0';`. Ini terjadi untuk `watermelon juice`, 16
karakter: pemeriksaan `length == capacity` membiarkan ke-16 tempat
terisi huruf, dan `'\0'` tidak punya tempat. `read_line` dari Bab 29
membesar ketika `length + 1 == capacity`, menyisakan satu tempat untuk
`'\0'`. Baris yang lebih pendek dari 16 karakter tidak pernah sampai ke
sini, itu sebabnya input test-nya punya satu baris dengan panjang tepat
segitu.

**Jalan 3:**

    ==193557==ERROR: AddressSanitizer: heap-use-after-free on address 0x744f40de0050 at pc 0x782f41ee9c35 bp 0x7ffe1d5ffbb0 sp 0x7ffe1d5ff358
    READ of size 1 at 0x744f40de0050 thread T0
        #0 0x782f41ee9c34 in strcmp ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:506
        #1 0x577bf7dcc50d in compare_pointers exercises/30/homework/05-sorted-lines.c:64
        #2 0x782f41e7ae82 in qsort_r ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:10048
        #3 0x577bf7dcc66d in main exercises/30/homework/05-sorted-lines.c:98
    ...
    freed by thread T0 here:
        #0 0x782f41f2a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x577bf7dcc592 in main exercises/30/homework/05-sorted-lines.c:78

    previously allocated by thread T0 here:
        #0 0x782f41f2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x577bf7dcc350 in read_line exercises/30/homework/05-sorted-lines.c:33

Stack trace-nya melewati `strcmp`, `compare_pointers` dan `qsort`
(`qsort` milik ASan menyebut dirinya `qsort_r`) sampai ke `main` di
baris 98. Bloknya dibebaskan di baris 78, `free(line);` untuk baris
kosong. Sesudah `free` itu, program terus berjalan dan menyimpan baris
yang sudah dibebaskan ke dalam daftar: `continue` yang seharusnya
melewati sisa loop tidak ada.

**Jalan 4:**

    apple
    fig
    pear
    watermelon juice
    4 different lines

    =================================================================
    ==193563==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 64 byte(s) in 4 object(s) allocated from:
        #0 0x7c7a6292b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x60a6308ed350 in read_line exercises/30/homework/05-sorted-lines.c:33
        #2 0x60a6308ed538 in main exercises/30/homework/05-sorted-lines.c:73
    ...
    Direct leak of 32 byte(s) in 1 object(s) allocated from:
        #0 0x7c7a6292a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x60a6308ed3b2 in read_line exercises/30/homework/05-sorted-lines.c:45
        #2 0x60a6308ed538 in main exercises/30/homework/05-sorted-lines.c:73
    ...
    SUMMARY: AddressSanitizer: 96 byte(s) leaked in 5 allocation(s).

Output-nya sekarang benar. Leak-nya adalah kelima baris yang tersimpan:
empat blok 16 byte dari `malloc`, dan `watermelon juice`, yang bloknya
dibesarkan `realloc` menjadi 32. Semuanya leak langsung karena
`free(lines)` membebaskan array yang menunjuk ke mereka. Setiap baris
harus dibebaskan sebelum array-nya.

**Solusi yang dikerjakan.**

```c
// Homework 30, challenge -- solution.
//
// Four fixes, in the order AddressSanitizer reports the bugs with the
// test input:
// 1. heap-buffer-overflow, WRITE of size 8 at lines[count] = line: the
//    array was sized with sizeof **lines (1 byte, a char) instead of
//    sizeof *lines (8 bytes, a char *).
// 2. heap-buffer-overflow, WRITE of size 1 in read_line, for the line
//    of 16 characters: the check length == capacity left no room for
//    the '\0'. It must be length + 1 == capacity.
// 3. heap-use-after-free in strcmp, called from qsort: the empty line
//    was freed and then stored anyway, because continue was missing.
// 4. LeakSanitizer: free(lines) freed only the array; every line leaked.
//    Each line is freed first, then the array.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

int compare_pointers(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    char **lines = NULL;
    size_t count = 0;
    size_t capacity = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        if (line[0] == '\0') {
            free(line);                 // skip empty lines
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            char **bigger = realloc(lines, new_capacity * sizeof *lines);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(line);
                break;
            }
            lines = bigger;
            capacity = new_capacity;
        }
        lines[count] = line;
        count++;
    }

    qsort(lines, count, sizeof *lines, compare_pointers);

    size_t different = 0;
    for (size_t i = 0; i < count; i++) {
        if (i == 0 || strcmp(lines[i], lines[i - 1]) != 0) {
            puts(lines[i]);
            different++;
        }
    }
    printf("%zu different lines\n", different);

    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
    return 0;
}
```

```bash
printf 'pear\napple\n\nwatermelon juice\npear\nfig\n' | ./sorted-lines
```

Output:

    apple
    fig
    pear
    watermelon juice
    4 different lines

dan tidak ada laporan. Urutan laporannya adalah urutan program
mencapai bug-bug itu: array-nya ditulis di baris pertama, baris 16
karakter datang keempat, pengurutan terjadi sesudah semua pembacaan,
dan pemeriksaan leak berjalan paling akhir.

**Kesalahan umum.**

- Memperbaiki beberapa hal sekaligus berdasarkan tebakan, sebelum
  membaca laporan berikutnya. Satu laporan, satu perbaikan, satu kali
  jalan menjaga setiap perubahan terikat pada satu bug.
- Memperbaiki use after free dengan menghapus `free(line);`.
  Laporannya hilang, dan baris kosong itu disimpan dan tercetak sebagai
  baris pertama yang kosong. `free`-nya sudah benar; `continue`-nya
  yang hilang.
- Hanya menguji dengan baris pendek. Jalan 2 butuh baris tepat 16
  karakter; tanpanya, bug di `read_line` tetap tersembunyi.
- Membebaskan array sebelum baris-barisnya. Loop-nya lalu membaca
  `lines[i]` dari blok yang sudah dibebaskan: use after free.

## Selesai?

Sekarang kamu bisa meng-compile dengan `-g -fsanitize=address`, membaca
laporan dari baris error sampai `SUMMARY`, membedakan overflow, use
after free, double free dan leak, dan kamu tahu bug mana yang tidak
bisa dilihat ASan dan cara mencegahnya.
[Mini-proyek Bagian 6, Frekuensi Kata](project-05-word-frequency.html),
menyatukan seluruh Bagian 6, dan memeriksa hasilnya dengan
AddressSanitizer.
