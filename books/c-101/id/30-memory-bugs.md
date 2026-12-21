# 30. Menemukan bug memori

Bab 22 sampai 29 terus bertemu masalah yang sama: program C bisa
membaca melewati ujung array, memakai blok sesudah `free`, atau lupa
membebaskannya, dan tetap mencetak output yang benar. Tidak ada yang
menghentikannya, dan kesalahannya baru muncul belakangan, di tempat
lain, atau di mesin lain.

Bab ini tentang menemukan kesalahan-kesalahan itu dengan sengaja,
sebelum mereka menemukanmu:

1. Warning compiler dulu: apa yang sudah ditangkap GCC.
2. AddressSanitizer, pemeriksa yang ada di dalam GCC dan mengawasi
   setiap akses memori saat program berjalan.
3. Membaca laporannya, dari atas ke bawah.
4. Satu laporan nyata untuk setiap kesalahan dari Bab 29, dan untuk
   loop off-by-one dari Bab 22.
5. Apa yang tidak ditemukannya: variabel yang belum diinisialisasi.
6. Kebiasaan yang mencegah bug-bug ini sejak awal.

Contoh-contohnya ada di `exercises/30/`. Setiap contoh sengaja berisi
bug.

## Warning compiler dulu

Pemeriksaan termurah adalah yang sudah kamu jalankan. `-Wall -Wextra`
sudah beberapa kali menangkap kesalahan memori di buku ini:

| Warning | Kesalahan | Bab |
|---|---|---|
| `'p' is used uninitialized` | pointer atau variabel dibaca sebelum punya nilai | 26 |
| `function returns address of local variable` | `return &lowest;` | 26, 29 |
| `pointer 'scores' used after 'free'` | use after free di fungsi yang sama | 29 |
| `'free' called on unallocated object` | `free` pada array lokal | bab ini |

Bab 22 menambahkan `-O2`. Untuk membuat program lebih cepat, GCC
menganalisisnya lebih teliti, dan beberapa warning hanya keluar dari
analisis itu: `iteration 5 invokes undefined behavior` untuk loop
off-by-one, dan `array subscript 5 is above array bounds`. Jadi
compile sesekali dengan `-O2`, meskipun kamu tidak butuh kecepatannya.
Warning adalah laporan bug yang gratis; baca setiap warning, dan
perbaiki sebelum mencari yang lain.

Yang tidak bisa dilihat compiler adalah segala sesuatu yang bergantung
pada nilai saat program berjalan: indeks yang diketik pengguna, ukuran
yang keluar dari perhitungan, pointer yang dibebaskan di dalam fungsi
lain. Untuk itu, pemeriksaannya harus terjadi saat program berjalan.

## AddressSanitizer

**AddressSanitizer**, disingkat ASan, adalah bagian dari GCC. Ia sudah
ter-install bersama `build-essential` di Bab 6. Menyalakannya cukup
dengan dua opsi tambahan di baris compile:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o off-by-one exercises/22/04-off-by-one.c

- **`-fsanitize=address`** membuat GCC menambahkan pemeriksaan sebelum
  setiap akses memori di kodemu, dan menyertakan library yang mengganti
  `malloc` dan `free` dengan versi yang mencatat setiap blok. Ia
  menaruh beberapa byte yang tidak dipakai, **red zone**, di sekitar
  setiap array dan setiap blok. Menyentuh red zone, atau blok yang sudah
  dibebaskan, menghentikan program dengan sebuah laporan.
- **`-g`** menyimpan **informasi debug** di dalam program: instruksi
  mesin mana berasal dari file, baris dan fungsi mana. Tanpanya,
  laporan hanya bisa menyebut nama fungsi, bukan baris. Opsi ini tidak
  mengubah apa yang dilakukan program.

Program pertama yang diperiksa adalah loop off-by-one dari Bab 22,
`exercises/22/04-off-by-one.c`, tanpa diubah. Loop-nya berjalan selama
`i <= count`, jadi putaran terakhir membaca `scores[5]` dari array
berisi lima elemen. Di-compile biasa, program itu mencetak
`Total: 410` dan terlihat baik-baik saja. Dengan AddressSanitizer:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o off-by-one exercises/22/04-off-by-one.c
./off-by-one
```

Output:

    =================================================================
    ==195205==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x74e2347f0034 at pc 0x5fa1b27ae481 bp 0x7fff0c0338b0 sp 0x7fff0c0338a0
    READ of size 4 at 0x74e2347f0034 thread T0
        #0 0x5fa1b27ae480 in main exercises/22/04-off-by-one.c:17
        #1 0x78e23682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #2 0x78e23682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #3 0x5fa1b27ae184 in _start (/home/budi/c-work/off-by-one+0x1184) (BuildId: ca8dd3f33f128d807085020f93f5ca14ccc8a2ef)

    Address 0x74e2347f0034 is located in stack of thread T0 at offset 52 in frame
        #0 0x5fa1b27ae258 in main exercises/22/04-off-by-one.c:11

      This frame has 1 object(s):
        [32, 52) 'scores' (line 12) <== Memory access at offset 52 overflows this variable
    HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
          (longjmp and C++ exceptions *are* supported)
    SUMMARY: AddressSanitizer: stack-buffer-overflow exercises/22/04-off-by-one.c:17 in main
    Shadow bytes around the buggy address:
      0x74e2347efd80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      ...
    ==195205==ABORTING

Laporan di sini dipotong: bagian "Shadow bytes" adalah tabel sekitar
tiga puluh baris, yang di sini hanya ditampilkan baris pertamanya dan
`...`. Program berhenti di pembacaan yang salah, jadi `Total:` tidak
pernah tercetak, dan exit status-nya 1. Di terminal, laporannya
berwarna.

Angka-angka yang diawali `0x` adalah alamat, dan `195205` adalah
**process ID**, nomor yang diberikan sistem untuk satu kali jalan ini.
Keduanya berubah setiap kali program dijalankan, jadi laporanmu tidak
akan sama persis digit demi digit. Selebihnya akan sama.

::: note
Path di laporan-laporan bab ini ditampilkan seperti di mesin pembaca
dari Bab 6, user `budi`, yang bekerja di `~/c-work`.
:::

## Membaca laporan

Laporannya terlihat panjang, tapi dibaca dengan urutan yang tetap, dan
sebagian besarnya boleh dilewati. Dari atas:

1. **Baris error.** `ERROR: AddressSanitizer: stack-buffer-overflow`
   adalah jenis kesalahannya. Sisa baris itu berisi alamat dan boleh
   diabaikan.
2. **Apa yang dilakukan program.** `READ of size 4` adalah pembacaan 4
   byte, satu `int`. `WRITE` berarti penugasan. Ukurannya membantu
   menemukan statement-nya: 4 adalah `int`, 1 sebuah `char`, 8 sebuah
   pointer atau `double`.
3. **Stack trace**, baris-baris bernomor `#0`, `#1`, ...: rantai
   pemanggilan yang berujung pada akses itu, yang paling dalam lebih
   dulu. Setiap baris menyebut sebuah fungsi dan, berkat `-g`, file dan
   barisnya. Baca ke bawah sampai baris pertama di file **milikmu**. Di
   sini itu `#0`, `main` di `exercises/22/04-off-by-one.c:17`, yaitu
   `total += scores[i];`. Baris-baris di bawahnya
   (`__libc_start_call_main`, `_start`) adalah library C yang memulai
   `main`; isinya sama di setiap laporan.
4. **Di mana memorinya.** Untuk array lokal: di variabel fungsi mana
   ia berada, dan daftar variabel itu beserta tempatnya. `[32, 52)
   'scores'` berarti `scores` menempati byte 32 sampai, tapi tidak
   termasuk, 52: 20 byte, lima `int`. Aksesnya di 52, byte pertama
   sesudahnya. Untuk blok heap, bagian ini menyebut besar bloknya dan
   di mana ia dialokasikan.
5. **`SUMMARY:`** mengulang jenis dan tempatnya dalam satu baris.
   Kalau laporannya bergulir lewat, baris inilah yang dicari.

Sisanya, `HINT` dan shadow bytes, untuk program yang tidak biasa dan
untuk orang yang mengerjakan AddressSanitizer itu sendiri. Buku ini
tidak pernah membutuhkannya.

Jadi laporan ini berkata: di `main`, di baris 17, program membaca 4
byte tepat sesudah ujung `scores`. Itu bug dari Bab 22, ditemukan saat
program berjalan, tanpa menebak.

::: try-this
Tanpa `-g`, compile `exercises/22/04-off-by-one.c` dengan
`-fsanitize=address` lalu jalankan. Apa yang ditampilkan baris `#0`
dan baris `SUMMARY` sebagai ganti `exercises/22/04-off-by-one.c:17`?
:::

## Heap buffer overflow

Kesalahan yang sama dengan blok dari `malloc` adalah
**heap-buffer-overflow**. Penyebab yang paling umum adalah yang sudah
diperingatkan Bab 29: lupa `+ 1` untuk `'\0'`. Ini
`exercises/30/01-heap-overflow.c`:

```c
// Chapter 30 example: this program has a bug on purpose. copy_string
// forgets the + 1 for the '\0', so memcpy writes one byte past the end
// of the block. The program still prints the right text. Compile it with
// AddressSanitizer to see the bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o heap-overflow exercises/30/01-heap-overflow.c
// Run:     ./heap-overflow

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t length = strlen(text);
    char *copy = malloc(length);            // BUG: no room for the '\0'
    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}

int main(void) {
    char *city = copy_string("Bandung");
    if (city == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    printf("City: %s\n", city);
    free(city);
    return 0;
}
```

Di-compile seperti biasa, tanpa `-g -fsanitize=address`, program ini
mencetak `City: Bandung` dan selesai normal. Dengan AddressSanitizer
(mulai dari sini shadow bytes tidak ditampilkan):

    =================================================================
    ==186245==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x708c297e0017 at pc 0x746c2a928d2d bp 0x7fff34756260 sp 0x7fff34755a08
    WRITE of size 8 at 0x708c297e0017 thread T0
        #0 0x746c2a928d2c in memcpy ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors_memintrinsics.inc:117
        #1 0x57a6ec5672ba in copy_string exercises/30/01-heap-overflow.c:17
        #2 0x57a6ec5672db in main exercises/30/01-heap-overflow.c:23
        #3 0x746c2a42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x746c2a42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x57a6ec5671a4 in _start (/home/budi/c-work/heap-overflow+0x11a4) (BuildId: fc6e474984432519b94fd092ae6a08aa897bef4b)

    0x708c297e0017 is located 0 bytes after 7-byte region [0x708c297e0010,0x708c297e0017)
    allocated by thread T0 here:
        #0 0x746c2a92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x57a6ec567294 in copy_string exercises/30/01-heap-overflow.c:15
        #2 0x57a6ec5672db in main exercises/30/01-heap-overflow.c:23
        #3 0x746c2a42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x746c2a42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x57a6ec5671a4 in _start (/home/budi/c-work/heap-overflow+0x11a4) (BuildId: fc6e474984432519b94fd092ae6a08aa897bef4b)

    SUMMARY: AddressSanitizer: heap-buffer-overflow exercises/30/01-heap-overflow.c:17 in copy_string
    ...
    ==186245==ABORTING

Baca dengan urutan yang sama:

- **Jenis**: `heap-buffer-overflow`, melewati ujung blok dari heap.
- **Akses**: `WRITE of size 8`. `memcpy` diminta menyalin 8 byte, 7
  huruf `Bandung` dan `'\0'`.
- **Stack trace**: `#0` adalah `memcpy`, di file library sanitizer,
  bukan file milikmu. ASan mengganti `memcpy` dengan versi yang
  memeriksa, jadi error-nya ditemukan di dalamnya. Baca ke bawah: `#1`
  adalah baris pertama di kodemu, `copy_string` di baris 17, panggilan
  `memcpy`. `#2` menunjukkan siapa yang memanggil `copy_string`:
  `main`, baris 23.
- **Bloknya**: `0 bytes after 7-byte region`. Bloknya 7 byte, dan
  penulisannya mengenai byte tepat sesudahnya. **`allocated by thread
  T0 here`** adalah stack trace kedua: dari mana blok itu berasal.
  `copy_string`, baris 15, `malloc(length)`. Tujuh byte untuk string 8
  byte: `+ 1`-nya hilang.

"0 bytes after" sebuah blok berarti byte pertama sesudah ujungnya:
hampir selalu off-by-one atau `'\0'` yang hilang. Angka yang lebih
besar, seperti `36 bytes after 4-byte region`, biasanya berarti ukuran
dalam elemen padahal yang dibutuhkan byte, seperti `malloc(count)`
tanpa `* sizeof *p`.

Perbaikannya adalah `malloc(length + 1)`. ASan menghentikan program di
dalam `copy_string`, jadi `City:` tidak pernah tercetak: **program
berhenti di error pertama**. Sesudah satu laporan diperbaiki, jalankan
lagi; mungkin ada laporan lain di belakangnya.

::: try-this
Bab 13 berkata bahwa `word[10] = 'x';` menulis di luar array 10
karakter tanpa komentar dari GCC. Tambahkan baris itu ke
`exercises/13/04-change-letters.c` sesudah `printf` pertama, lalu
compile dan jalankan dengan `-g -fsanitize=address`. Apa jenis
error-nya, READ atau WRITE, dan berapa ukurannya?
:::

## Use after free

`exercises/30/02-use-after-free.c` menyimpan daftar salinan nama dan
mencari yang terpanjang. Lalu ia membebaskan nama-namanya satu
statement terlalu cepat:

```c
// Chapter 30 example: this program has a bug on purpose. main frees the
// names, then prints the longest one, which was one of the freed blocks.
// GCC does not warn, because the free happens inside another function.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o use-after-free exercises/30/02-use-after-free.c
// Run:     ./use-after-free

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void free_names(char *names[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
}

// Returns the longest name. It points into the list; it is not a copy.
const char *longest_name(char *names[], size_t count) {
    const char *longest = names[0];
    for (size_t i = 1; i < count; i++) {
        if (strlen(names[i]) > strlen(longest)) {
            longest = names[i];
        }
    }
    return longest;
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    char *names[3] = {NULL};

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            free_names(names, i);
            return 1;
        }
    }

    const char *longest = longest_name(names, 3);
    free_names(names, 3);
    printf("Longest: %s\n", longest);    // BUG: longest was freed above
    return 0;
}
```

Tanpa ASan, satu kali jalan mencetak `Longest: ` diikuti beberapa byte
sampah. Blok yang sudah dibebaskan itu sudah dipakai ulang oleh library
C untuk catatan internalnya. Jalan yang lain, atau program yang lain,
bisa mencetak `Keiko` dan menyembunyikan bug-nya sama sekali. Dengan
ASan:

    =================================================================
    ==186249==ERROR: AddressSanitizer: heap-use-after-free on address 0x77d02f7e0030 at pc 0x7bb0308d0cae bp 0x7fffb772b330 sp 0x7fffb772aaa8
    READ of size 2 at 0x77d02f7e0030 thread T0
        #0 0x7bb0308d0cad in printf_common ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors_format.inc:567
        #1 0x7bb0308f18d3 in vprintf ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:1731
        #2 0x7bb0308f3aa4 in printf ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:1791
        #3 0x6475f0ece7b6 in main exercises/30/02-use-after-free.c:53
        #4 0x7bb03042a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #5 0x7bb03042a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #6 0x6475f0ece244 in _start (/home/budi/c-work/use-after-free+0x1244) (BuildId: 186c42b5d2b5ecd073f2319f4f43b0b8d3d644f6)

    0x77d02f7e0030 is located 0 bytes inside of 6-byte region [0x77d02f7e0030,0x77d02f7e0036)
    freed by thread T0 here:
        #0 0x7bb03092a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x6475f0ece3bc in free_names exercises/30/02-use-after-free.c:23
        #2 0x6475f0ece798 in main exercises/30/02-use-after-free.c:52
        #3 0x7bb03042a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7bb03042a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6475f0ece244 in _start (/home/budi/c-work/use-after-free+0x1244) (BuildId: 186c42b5d2b5ecd073f2319f4f43b0b8d3d644f6)

    previously allocated by thread T0 here:
        #0 0x7bb03092b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x6475f0ece338 in copy_string exercises/30/02-use-after-free.c:14
        #2 0x6475f0ece6e1 in main exercises/30/02-use-after-free.c:43
        #3 0x7bb03042a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7bb03042a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6475f0ece244 in _start (/home/budi/c-work/use-after-free+0x1244) (BuildId: 186c42b5d2b5ecd073f2319f4f43b0b8d3d644f6)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/30/02-use-after-free.c:53 in main
    ...
    ==186249==ABORTING

Laporan ini punya **tiga** stack trace, dan bersama-sama ketiganya
menceritakan seluruh riwayat blok itu:

- **Aksesnya**: `printf` membaca blok itu (`#0` sampai `#2` ada di
  dalam `printf`), dipanggil dari `main` di baris 53, yaitu
  `printf("Longest: ...")`.
- **`freed by thread T0 here`**: `free` dipanggil di `free_names` di
  baris 23, yang dipanggil `main` di baris 52.
- **`previously allocated by thread T0 here`**: bloknya dibuat oleh
  `malloc` di `copy_string` di baris 14, dipanggil dari `main` di baris
  43. Region-nya 6 byte: `Keiko` dan `'\0'`-nya.

`READ of size 2` adalah apa yang hendak dibaca `printf` dari byte-byte
yang sudah dibebaskan. Untuk use after free, ukurannya tidak banyak
berarti; jenis dan ketiga tempat itulah yang menjelaskan semuanya.
Perbaikannya adalah memindahkan `free_names(names, 3);` ke sesudah
`printf`: pemakaian terakhir sebuah blok harus datang sebelum
`free`-nya.

GCC memberi warning untuk use after free di Bab 29, ketika `free` dan
pemakaiannya ada di fungsi yang sama. Di sini `free` ada di dalam
`free_names`, jadi GCC tidak melihatnya. ASan tidak peduli di mana
`free` itu terjadi.

## Double free

Sebuah blok harus dibebaskan tepat satu kali.
`exercises/30/03-double-free.c` punya dua pointer ke nama yang sama dan
membebaskan lewat keduanya:

```c
// Chapter 30 example: this program has a bug on purpose. winner is a
// second pointer to one of the names, and the program frees through
// both: the list frees every name, then winner frees one of them again.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o double-free exercises/30/03-double-free.c
// Run:     ./double-free

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void free_names(char *names[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    int scores[3] = {82, 91, 67};
    char *names[3] = {NULL};

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            free_names(names, i);
            return 1;
        }
    }

    size_t best = 0;
    for (size_t i = 1; i < 3; i++) {
        if (scores[i] > scores[best]) {
            best = i;
        }
    }
    char *winner = names[best];
    printf("Winner: %s\n", winner);

    free_names(names, 3);
    free(winner);                       // BUG: names[best] is already freed
    return 0;
}
```

Tanpa ASan, glibc menyadari yang satu ini:

    Winner: Keiko
    free(): double free detected in tcache 2
    Aborted (core dumped)

Pesan itu menyebut apa yang terjadi, tapi tidak di mana. Dengan ASan:

    Winner: Keiko
    =================================================================
    ==186254==ERROR: AddressSanitizer: attempting double-free on 0x7a6c593e0030 in thread T0:
        #0 0x7e4c5a52a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x613f9c8e68fd in main exercises/30/03-double-free.c:51
        #2 0x7e4c5a02a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7e4c5a02a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x613f9c8e6284 in _start (/home/budi/c-work/double-free+0x1284) (BuildId: 77754dce12ef8a4102d3593646906168a11304be)

    0x7a6c593e0030 is located 0 bytes inside of 6-byte region [0x7a6c593e0030,0x7a6c593e0036)
    freed by thread T0 here:
        #0 0x7e4c5a52a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x613f9c8e63fc in free_names exercises/30/03-double-free.c:23
        #2 0x613f9c8e68ee in main exercises/30/03-double-free.c:50
        #3 0x7e4c5a02a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7e4c5a02a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x613f9c8e6284 in _start (/home/budi/c-work/double-free+0x1284) (BuildId: 77754dce12ef8a4102d3593646906168a11304be)

    previously allocated by thread T0 here:
        #0 0x7e4c5a52b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x613f9c8e6378 in copy_string exercises/30/03-double-free.c:14
        #2 0x613f9c8e66fc in main exercises/30/03-double-free.c:33
        #3 0x7e4c5a02a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7e4c5a02a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x613f9c8e6284 in _start (/home/budi/c-work/double-free+0x1284) (BuildId: 77754dce12ef8a4102d3593646906168a11304be)

    SUMMARY: AddressSanitizer: attempting double-free exercises/30/03-double-free.c:51 in main
    ==186254==ABORTING

Stack trace pertama adalah `free` yang kedua, baris 51. `freed by`
adalah yang pertama, di dalam `free_names`. Dua tempat membebaskan
blok yang sama, jadi pertanyaannya adalah pertanyaan dari Bab 29:
**siapa pemiliknya?** Daftar itu memiliki setiap nama; `winner` hanya
meminjam satu untuk dicetak. Perbaikannya adalah menghapus
`free(winner);`. Supaya peminjaman itu terlihat di tipenya, `winner`
bisa dibuat `const char *`: maka `free(winner)` mendapat warning
tentang `const` yang dibuang.

`Winner: Keiko` muncul lebih dulu di sini karena program mencetaknya
sebelum `free` yang salah. Output yang datang sebelum laporan adalah
program yang bekerja normal sampai bug-nya.

## Memory leak

Leak tidak merusak apa pun saat ia terjadi, jadi tidak ada akses yang
bisa dihentikan. Sebagai gantinya, ASan menyertakan **LeakSanitizer**,
yang berjalan saat program selesai: ia mencari blok yang tidak pernah
dibebaskan dan yang sudah tidak ditunjuk pointer mana pun di program.
Di Linux ia menyala secara default dengan `-fsanitize=address`.

`exercises/30/04-leak.c` punya dua leak:

```c
// Chapter 30 example: this program has two leaks on purpose. Each
// shouted copy is printed and never freed, and at the end neither the
// names nor the array that holds them are freed. The output is right;
// LeakSanitizer reports the leaks when the program ends.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o leak exercises/30/04-leak.c
// Run:     ./leak

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Returns a new upper-case copy of text, or NULL. The caller must free it.
char *shout(const char *text) {
    char *loud = copy_string(text);
    if (loud == NULL) {
        return NULL;
    }
    for (char *p = loud; *p != '\0'; p++) {
        *p = (char) toupper(*p);
    }
    return loud;
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    char **names = malloc(3 * sizeof *names);
    if (names == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            return 1;
        }
    }

    for (size_t i = 0; i < 3; i++) {
        char *loud = shout(names[i]);
        if (loud == NULL) {
            puts("Not enough memory.");
            return 1;
        }
        printf("%s! ", loud);           // BUG: loud is never freed
    }
    printf("\n");

    return 0;                           // BUG: names and the array leak
}
```

Seluruh jalannya, dengan output program sendiri lebih dulu:

    ANA! KEIKO! BUDI! 

    =================================================================
    ==186256==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 24 byte(s) in 1 object(s) allocated from:
        #0 0x7eadec92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x60306686958d in main exercises/30/04-leak.c:37
        #2 0x7eadec42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7eadec42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x603066869264 in _start (/home/budi/c-work/leak+0x1264) (BuildId: 1caf04a11a509f634454b7e43a94c389ed6bdd49)

    Direct leak of 15 byte(s) in 3 object(s) allocated from:
        #0 0x7eadec92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x603066869358 in copy_string exercises/30/04-leak.c:16
        #2 0x60306686939c in shout exercises/30/04-leak.c:25
        #3 0x60306686970c in main exercises/30/04-leak.c:52
        #4 0x7eadec42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #5 0x7eadec42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #6 0x603066869264 in _start (/home/budi/c-work/leak+0x1264) (BuildId: 1caf04a11a509f634454b7e43a94c389ed6bdd49)

    Indirect leak of 15 byte(s) in 3 object(s) allocated from:
        #0 0x7eadec92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x603066869358 in copy_string exercises/30/04-leak.c:16
        #2 0x603066869625 in main exercises/30/04-leak.c:44
        #3 0x7eadec42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7eadec42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x603066869264 in _start (/home/budi/c-work/leak+0x1264) (BuildId: 1caf04a11a509f634454b7e43a94c389ed6bdd49)

    SUMMARY: AddressSanitizer: 54 byte(s) leaked in 7 allocation(s).

Laporan leak adalah daftar kelompok. Blok-blok yang bocor dari tempat
yang sama dihitung bersama, dan setiap kelompok punya satu stack trace:
di mana blok-blok itu dialokasikan. Laporan ini tidak bisa menyebut di
mana seharusnya blok itu dibebaskan; itu kamu yang memutuskan, dengan
aturan kepemilikan dari Bab 29.

- **`Direct leak of 24 byte(s) in 1 object(s)`**, dari `main` baris 37:
  array `names`, 3 pointer masing-masing 8 byte. Tidak ada pointer di
  mana pun yang masih menunjuknya, jadi ini leak **langsung** (direct).
- **`Direct leak of 15 byte(s) in 3 object(s)`**, dari `copy_string`,
  dipanggil oleh `shout`, dipanggil oleh `main` di baris 52: tiga
  salinan yang diteriakkan, `ANA`, `KEIKO` dan `BUDI`, 4 + 6 + 5 byte.
  Satu per putaran loop; setiap putaran menimpa `loud` dan kehilangan
  blok dari putaran sebelumnya.
- **`Indirect leak of 15 byte(s) in 3 object(s)`**, dari `copy_string`
  yang dipanggil `main` di baris 44: ketiga nama. Masih ada yang
  menunjuk ke sana, yaitu array `names` yang bocor, tapi tidak ada yang
  menunjuk ke array itu. Leak **tidak langsung** (indirect) adalah blok
  yang hanya bisa dicapai dari blok lain yang bocor. Perbaiki leak
  langsung lebih dulu: membebaskan array dengan benar (setiap nama, lalu
  array-nya) ikut memperbaiki leak ini.

Dua perbaikannya: `free(loud);` sesudah `printf` di dalam loop, dan
sebelum `return 0;` sebuah loop yang membebaskan `names[i]`, lalu
`free(names);`.

Perhatikan bahwa laporan leak mengubah **exit status** menjadi 1,
meskipun `main` me-return 0. Bab 38 menunjukkan di mana exit status
dipakai.

::: try-this
Perbaiki hanya leak kedua di `exercises/30/04-leak.c`: bebaskan setiap
nama, lalu array-nya, di akhir `main`. Jalankan lagi. Kelompok mana
yang tersisa? Lalu bebaskan `names` tapi tidak nama-nama di dalamnya:
leak jenis apa nama-nama itu sekarang, dan kenapa?
:::

## Mengembalikan alamat variabel lokal

Bab 26 menunjukkan `return &lowest;`, yang ditangkap GCC dengan warning
dan diubah menjadi `NULL`. Lewat satu pointer tambahan, GCC tidak lagi
melihatnya. Ini `exercises/30/05-return-local.c`:

```c
// Chapter 30 example: this program has a bug on purpose. lowest_of
// returns the address of its local variable lowest, through a second
// pointer, so GCC does not warn. Without AddressSanitizer the program
// prints the right number, because nothing has reused that memory yet.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o return-local exercises/30/05-return-local.c
// Run:     ./return-local

#include <stdio.h>

int *lowest_of(const int values[], size_t count) {
    int lowest = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < lowest) {
            lowest = values[i];
        }
    }
    int *result = &lowest;
    return result;                      // BUG: lowest ends with the call
}

int main(void) {
    int temps[5] = {31, 28, 33, 27, 30};
    int *lowest = lowest_of(temps, 5);
    printf("Lowest: %d\n", *lowest);
    return 0;
}
```

Program ini di-compile tanpa warning, dan build biasa mencetak
`Lowest: 27`, jawaban yang benar, dari memori yang sudah bukan milik
siapa-siapa. Dengan ASan:

    =================================================================
    ==186260==ERROR: AddressSanitizer: stack-use-after-return on address 0x6c90926f0020 at pc 0x594c8d5926ff bp 0x7ffe3b5e4c10 sp 0x7ffe3b5e4c00
    READ of size 4 at 0x6c90926f0020 thread T0
        #0 0x594c8d5926fe in main exercises/30/05-return-local.c:24
        #1 0x70909482a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #2 0x70909482a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #3 0x594c8d5921a4 in _start (/home/budi/c-work/return-local+0x11a4) (BuildId: c20fbe2fa2a01753bf83804ae59861d404f39340)

    Address 0x6c90926f0020 is located in stack of thread T0 at offset 32 in frame
        #0 0x594c8d592278 in lowest_of exercises/30/05-return-local.c:10

      This frame has 1 object(s):
        [32, 36) 'lowest' (line 11) <== Memory access at offset 32 is inside this variable
    HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
          (longjmp and C++ exceptions *are* supported)
    SUMMARY: AddressSanitizer: stack-use-after-return exercises/30/05-return-local.c:24 in main
    ...
    ==186260==ABORTING

**`stack-use-after-return`**: `main`, baris 24, membaca 4 byte yang
dulunya variabel `lowest` milik `lowest_of` (dideklarasikan di baris
11), sesudah `lowest_of` kembali.

Pemeriksaan ini lebih mahal daripada yang lain, jadi ASan punya opsi
run-time untuknya. Di GCC pada Ubuntu buku ini, opsi itu menyala secara
default. Opsi run-time ditaruh di environment variable `ASAN_OPTIONS`,
dan `help=1` menampilkan semuanya beserta nilainya saat ini:

```bash
ASAN_OPTIONS=help=1 ./return-local
```

Output:

    ...
    	detect_stack_use_after_return
    		- Enables stack-use-after-return checking at run-time. (Current Value: true)
    ...

Kalau punyamu menunjukkan `false` (versi GCC yang lebih lama
mematikannya), nyalakan untuk satu kali jalan:

    ASAN_OPTIONS=detect_stack_use_after_return=1 ./return-local

Dengan pemeriksaan itu dimatikan (`detect_stack_use_after_return=0`),
program ini juga mencetak `Lowest: 27` di bawah ASan, tanpa laporan.

## Yang tidak ditemukan AddressSanitizer

ASan memeriksa di mana memori dibaca dan ditulis. Ia **tidak**
memeriksa apakah sebuah nilai pernah diberikan.
`exercises/30/06-uninitialised.c`:

```c
// Chapter 30 example: this program has a bug on purpose. total is never
// set to 0, so the sum starts from whatever was in that memory.
// AddressSanitizer does not report it; -O2 makes GCC warn about it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o uninitialised exercises/30/06-uninitialised.c
// Run:     ./uninitialised

#include <stdio.h>

int sum(const int *values, size_t count) {
    int total;                          // BUG: should be int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int scores[4] = {70, 85, 90, 95};
    printf("Total: %d\n", sum(scores, 4));
    return 0;
}
```

Program ini di-compile tanpa warning, dengan atau tanpa ASan. Satu kali
jalan biasa mencetak `Total: 480`; dengan ASan, `Total: 33104`.
Keduanya salah (jawabannya 340), dan tidak satu pun punya laporan:
`total` adalah variabel sungguhan di dalam memori `sum`, jadi setiap
akses ke sana diizinkan. Dengan `-O2`, GCC menemukannya:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -O2 -o uninitialised exercises/30/06-uninitialised.c
```

Output:

    exercises/30/06-uninitialised.c: In function 'sum':
    exercises/30/06-uninitialised.c:12:15: warning: 'total' may be used uninitialized [-Wmaybe-uninitialized]
       12 |         total += values[i];
          |         ~~~~~~^~~~~~~~~~~~
    exercises/30/06-uninitialised.c:10:9: note: 'total' was declared here
       10 |     int total;                          // BUG: should be int total = 0;
          |         ^~~~~
    exercises/30/06-uninitialised.c: In function 'main':
    exercises/30/06-uninitialised.c:10:9: warning: 'total' is used uninitialized [-Wuninitialized]

Warning kedua datang dari `main` karena `-O2` menyalin `sum` ke dalam
`main`, tempat ia dipanggil. Hal yang sama berlaku untuk memori dari
`malloc`, yang juga tidak diinisialisasi (Bab 29): membacanya sebelum
menulisnya tidak menghasilkan laporan ASan.

Dua pertahanan, dan yang kedua selalu berhasil:

- **Compile sesekali dengan `-O2`** dan baca warning-nya. GCC tidak
  menemukan setiap kasus.
- **Beri setiap variabel nilai di tempat ia dideklarasikan**:
  `int total = 0;`, `char *line = NULL;`, `char buffer[50] = "";`. Buku
  ini melakukannya sejak Bab 11, persis karena alasan ini. Pakai
  `calloc` kalau sebuah blok harus mulai dari nol.

ASan juga hanya menemukan bug **di jalur yang dilalui program**. Kalau
off-by-one-nya ada di cabang yang hanya berjalan untuk baris kosong,
test tanpa baris kosong berjalan bersih. Test juga dengan input yang
tidak biasa: kosong, satu item, baris kosong, baris yang sangat
panjang, tepat di ukuran tempat sebuah buffer membesar.

## Dua build

ASan membuat program lebih lambat, sering sekitar dua kali lebih
lambat, dan memakai memori jauh lebih banyak, untuk red zone dan untuk
menahan blok yang sudah dibebaskan supaya tidak langsung dipakai ulang,
agar use after free bisa tertangkap. Jadi simpan dua baris compile:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o word-count word-count.c
    gcc -std=c17 -Wall -Wextra -pedantic -O2 -o word-count word-count.c

Yang pertama untuk menulis dan menguji: jalankan setiap test dengan
build itu. Yang kedua adalah build biasa, untuk memakai programnya, dan
sekaligus memberi warning `-O2`. Program yang benar berperilaku sama di
kedua build. Mulai dari sini, contoh-contoh di buku ini tetap memakai
baris compile biasa, dan kamu bisa menambahkan `-g -fsanitize=address`
setiap kali menguji.

Jalan yang bersih di bawah ASan tidak mencetak apa pun tambahan.
`read_line` dari Bab 29, dengan input yang membuat buffer-nya membesar
lima kali:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o read-line exercises/29/07-read-line.c
(echo short; printf '%0300d\n' 0; echo; printf 'no newline at end') | ./read-line
```

Output:

    1: 5 characters, starts "short"
    2: 300 characters, starts "0000000000"
    3: 0 characters, starts ""
    4: 17 characters, starts "no newline"
    4 lines

Tidak ada laporan, tidak ada leak, exit status 0.

## Nama-namanya, dalam satu tabel

| Laporan berkata | Kesalahan |
|---|---|
| `stack-buffer-overflow` | indeks melewati ujung (atau sebelum awal) array lokal |
| `global-buffer-overflow` | sama, untuk array global atau `static` |
| `heap-buffer-overflow` | melewati ujung blok dari `malloc`: `+ 1` atau `* sizeof *p` yang hilang |
| `heap-use-after-free` | blok dipakai sesudah `free`, atau sesudah `realloc` memindahkannya |
| `attempting double-free` | blok dibebaskan dua kali: dua pemilik |
| `attempting free on address which was not malloc()-ed` | `free` pada array lokal, literal, atau tengah sebuah blok |
| `stack-use-after-return` | pointer ke variabel lokal dipakai sesudah fungsinya kembali |
| `LeakSanitizer: detected memory leaks` | blok yang tidak pernah dibebaskan |

## Kebiasaan

ASan menemukan bug sesudah bug itu ditulis. Kebiasaan-kebiasaan ini
mencegah sebagian besarnya ditulis:

- **Inisialisasi setiap variabel di tempat ia dideklarasikan.** Angka
  dengan `0`, pointer dengan `NULL` atau dengan yang akan ditunjuknya,
  buffer dengan `""`. Inilah satu-satunya pertahanan terhadap bug yang
  tidak bisa dilihat ASan.
- **Periksa setiap `malloc`, `calloc` dan `realloc`.** Dan taruh hasil
  `realloc` di pointer sementara.
- **Ukur blok dengan `count * sizeof *p`, dan string dengan `+ 1`.**
- **Satu pemilik membebaskan setiap blok.** Tulis di komentar fungsi
  kalau pemanggil harus membebaskan hasilnya. Pointer kedua ke sebuah
  blok hanya meminjamnya.
- **Isi pointer dengan `NULL` sesudah `free`** kalau variabelnya masih
  dipakai. `free` berikutnya pada pointer itu tidak melakukan apa-apa,
  dan pemakaian berikutnya langsung crash alih-alih membaca data basi.
- **Jangan simpan pointer ke dalam blok yang bisa membesar.** `realloc`
  bisa memindahkannya; simpan indeks saja.
- **Perbaiki warning lebih dulu**, dengan `-Wall -Wextra`, dan lihat
  `-O2` sesekali.
- **Test dengan ASan sebelum kamu menyebut programnya selesai**,
  termasuk input yang tidak biasa. Perbaiki laporan pertama, lalu
  jalankan lagi.

## PR

File PR ada di `exercises/30/homework/`. Setiap starter bisa di-compile
tanpa warning dan dijalankan, dan sengaja berisi bug: tugasnya adalah
menemukannya dengan AddressSanitizer (Soal 4: dengan compiler) dan
memperbaikinya. Compile setiap file dengan `-g -fsanitize=address`,
seperti di baris Compile-nya.

::: homework
### Soal 1 — Baca laporannya

Buka `exercises/30/homework/01-average.c`. Jalankan dengan ASan, dan
sebelum mengubah apa pun, catat dari laporannya: jenis error-nya, READ
atau WRITE dan ukurannya, file, baris dan fungsi tempat terjadinya,
serta baris tempat bloknya dialokasikan dan ukurannya. Lalu
perbaiki:

    Readings: 18 22 19 25 21
    Average: 21.0

### Soal 2 — Tambal leak-nya

Buka `exercises/30/homework/02-tags.c`. Output-nya benar, dan
LeakSanitizer melaporkan dua kelompok leak di akhir. Tambahkan
pemanggilan `free` yang hilang, termasuk di jalur "Not enough memory.",
supaya jalannya berakhir tanpa laporan:

    #red #green #blue
    3 tags

### Soal 3 — Pointer ke blok yang sudah pindah

Buka `exercises/30/homework/03-stale-pointer.c`. Program ini menyimpan
pointer ke angka terbesar di daftar yang terus membesar. Jalankan
dengan ASan dan ketik 7, 3, 42, 5, 8, 1, 9, 6, 2, satu per baris.
Fungsi apa yang disebut bagian `freed by`? Perbaiki programnya dengan
menyimpan indeks angka terbesar, bukan pointer:

    9 numbers, capacity 16
    Largest: 42 (number 3)

### Soal 4 — Bug yang tidak dilihat ASan

Buka `exercises/30/homework/04-quiet-bug.c`. Di bawah ASan total-nya
salah dan tidak ada laporan. Compile dengan `-O2` (tanpa
`-fsanitize=address`), baca warning-nya, dan perbaiki bug-nya:

    banana: 3
    sky: 0
    queue: 4
    Total: 7

### Tantangan — Buat jalannya bersih

Buka `exercises/30/homework/05-sorted-lines.c`. Program ini membaca
baris-baris, melewati yang kosong, mengurutkan sisanya dan mencetak
setiap baris yang berbeda satu kali. Ada empat bug memori di dalamnya.
Jalankan dengan input test dari komentar header-nya, perbaiki bug di
laporan pertama, jalankan lagi, dan ulangi sampai jalannya berakhir
tanpa laporan. Catat jenis setiap bug sambil jalan:

```bash
printf 'pear\napple\n\nwatermelon juice\npear\nfig\n' | ./sorted-lines
```

Output:

    apple
    fig
    pear
    watermelon juice
    4 different lines
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](30-memory-bugs-solutions.html).
