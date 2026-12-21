# 25. Header file dan beberapa source file

Semua program sejauh ini berada dalam satu file `.c`. Dengan fungsi,
file itu cepat membesar, dan sebagian fungsi berguna di lebih dari satu
program. C memungkinkan kamu memecah program ke beberapa **source file**
(`.c`) dan membagikan apa yang ditawarkan masing-masing lewat **header
file** (`.h`).

Bab ini menunjukkan apa yang dilakukan `#include`, cara memecah program
menjadi satu header dan dua source file, cara GCC meng-compile dan
me-link-nya, dan cara membaca error linker yang menyertainya. Bab ini
juga menjelaskan baris `#include <stdio.h>` yang di Bab 07 kamu salin
begitu saja.

## Apa yang sebenarnya dilakukan `#include`

Sebelum GCC meng-compile sebuah file, tahap pertama yang disebut
**preprocessor** membacanya. Preprocessor menangani baris-baris yang
diawali `#`. Untuk `#include`, yang dilakukannya sederhana: baris itu
diganti dengan seluruh isi file yang disebut. Ini salin-tempel, yang
dikerjakan untukmu.

Hasilnya bisa kamu lihat. `gcc -E` hanya menjalankan preprocessor dan
mencetak apa yang akan diterima compiler; `-P` membuang penanda baris
dari GCC. Dari folder `c-work`-mu, hitung jadi berapa baris
`exercises/07/01-hello.c`:

```bash
gcc -E -P exercises/07/01-hello.c | wc -l
```

Output:

    311

File-nya 10 baris. Sekitar 300 sisanya berasal dari `stdio.h`. `tail`
menampilkan bagian akhirnya, tempat kodemu sendiri berada:

```bash
gcc -E -P exercises/07/01-hello.c | tail -n 6
```

Output:

    extern int __overflow (FILE *, int);

    int main(void) {
        printf("Hello, world!\n");
        return 0;
    }

Komentarnya juga hilang: preprocessor membuangnya. Sebagian besar dari
300 baris itu adalah **deklarasi**, baris yang memberi tahu compiler nama,
parameter, dan tipe nilai kembali sebuah fungsi, tanpa isinya. Ini
deklarasi untuk `printf`:

```bash
gcc -E -P exercises/07/01-hello.c | grep "int printf ("
```

Output:

    extern int printf (const char *__restrict __format, ...);

Ini sebuah prototype, jenis yang sama dengan yang kamu tulis di Bab 21,
hanya lebih sulit dibaca. `const char *` adalah cara lain menulis
parameter teks (Bab 28 menjelaskan `*`-nya), `...` berarti "argumen
tambahan berapa pun", dan `extern` dijelaskan di bawah. Isi `printf`
tidak ada di `stdio.h`. Isinya sudah lama di-compile ke dalam library C,
yang ditambahkan linker ke setiap program (Bab 10).

Jadi `#include <stdio.h>` memberi file-mu prototype fungsi-fungsi
input/output, supaya compiler bisa memeriksa setiap pemanggilan. Itulah
tugas sebuah header: **header menyebut apa yang ada; kodenya ada di
tempat lain**.

## Satu program, tiga file

Ini `exercises/25/01-dice-one-file.c`, program kecil bergaya Bab 21:
prototype di atas, `main`, lalu definisinya.

```c
// Chapter 25 example: a small dice program in one file, before the split.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o dice-one exercises/25/01-dice-one-file.c
// Run:     ./dice-one

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int roll_die(int sides);
int roll_dice(int count, int sides);

int main(void) {
    srand(time(NULL));

    printf("One six-sided die: %d\n", roll_die(6));
    printf("Two six-sided dice: %d\n", roll_dice(2, 6));
    printf("One twenty-sided die: %d\n", roll_die(20));
    return 0;
}

int roll_die(int sides) {
    return rand() % sides + 1;
}

int roll_dice(int count, int sides) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += roll_die(sides);
    }
    return total;
}
```

    One six-sided die: 3
    Two six-sided dice: 8
    One twenty-sided die: 6

Angkanya acak, jadi punyamu berbeda. Kedua fungsi dadu itu bisa dipakai
di permainan apa pun. Untuk memakainya di program lain, kamu harus
menyalinnya, lalu memperbaiki setiap bug dua kali. Lebih baik fungsi itu
pindah ke file-nya sendiri. Folder `exercises/25/02-dice/` berisi versi
yang sudah dipecah, dalam tiga file.

`dice.h`, header-nya, berisi prototype:

```c
// Chapter 25 example: the header of the dice module. Prototypes only.

#ifndef DICE_H
#define DICE_H

int roll_die(int sides);
int roll_dice(int count, int sides);
int dice_rolls_made(void);

#endif
```

`dice.c` berisi definisi:

```c
// Chapter 25 example: the dice module. The definitions of the functions
// declared in dice.h, plus a counter and a helper that are private to
// this file.

#include <stdlib.h>

#include "dice.h"

static int rolls_made = 0;

static int at_least_two(int sides) {
    if (sides < 2) {
        return 2;
    }
    return sides;
}

int roll_die(int sides) {
    rolls_made++;
    return rand() % at_least_two(sides) + 1;
}

int roll_dice(int count, int sides) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += roll_die(sides);
    }
    return total;
}

int dice_rolls_made(void) {
    return rolls_made;
}
```

`main.c` meng-include header itu dan memakai fungsinya:

```c
// Chapter 25 example: the dice program split into main.c, dice.c and dice.h.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o dice exercises/25/02-dice/main.c exercises/25/02-dice/dice.c
// Run:     ./dice

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "dice.h"

int main(void) {
    srand(time(NULL));

    printf("One six-sided die: %d\n", roll_die(6));
    printf("Two six-sided dice: %d\n", roll_dice(2, 6));
    printf("One twenty-sided die: %d\n", roll_die(20));
    printf("Dice rolled: %d\n", dice_rolls_made());
    return 0;
}
```

Modul dadu ini juga menghitung lemparannya, dan punya fungsi pembantu
yang mengubah dadu dengan kurang dari dua sisi menjadi dadu dua sisi.
Keduanya ditandai `static`; bagian tentang `static` di bawah menjelaskan
alasannya.

Untuk membuat programnya, berikan **kedua** file `.c` ke GCC. Header-nya
tidak ada di perintah: baris `#include` yang membawanya masuk.

    gcc -std=c17 -Wall -Wextra -pedantic -o dice exercises/25/02-dice/main.c exercises/25/02-dice/dice.c
    ./dice

Output:

    One six-sided die: 3
    Two six-sided dice: 8
    One twenty-sided die: 6
    Dice rolled: 4

Empat lemparan: satu, dua untuk `roll_dice(2, 6)`, dan satu lagi.

Pembagiannya mengikuti satu aturan:

| File | Berisi | Dibaca oleh |
|---|---|---|
| `dice.h` | prototype: *apa* yang ditawarkan modul | setiap file yang memakai modul, dan `dice.c` sendiri |
| `dice.c` | definisi: *bagaimana* caranya, dan fungsi pembantu yang privat | compiler, sekali |
| `main.c` | programnya, yang memakai modul | compiler, sekali |

Sebuah header beserta file `.c`-nya sering disebut **modul**. Nama
fungsinya diawali nama modul (`dice_rolls_made`), supaya pembaca `main.c`
tahu dari mana fungsi itu berasal. Nama pendek yang sudah jelas seperti
`roll_die` juga tidak apa-apa.

::: note
Shell bisa mengisi nama file untukmu: `exercises/25/02-dice/*.c` berarti
semua file `.c` di folder itu. Baris `// Compile:` di buku ini menulis
file-nya satu per satu, supaya kamu bisa melihat persis apa yang
di-compile.
:::

Preprocessor menempelkan `dice.h` ke dalam `main.c` persis seperti ia
menempelkan `stdio.h`. Baris-baris terakhir dari
`gcc -E -P exercises/25/02-dice/main.c`:

    int roll_die(int sides);
    int roll_dice(int count, int sides);
    int dice_rolls_made(void);
    int main(void) {
        srand(time(((void *)0)));
        printf("One six-sided die: %d\n", roll_die(6));
        printf("Two six-sided dice: %d\n", roll_dice(2, 6));
        printf("One twenty-sided die: %d\n", roll_die(20));
        printf("Dice rolled: %d\n", dice_rolls_made());
        return 0;
    }

Ketiga prototype berdiri tepat di atas `main`, tempat Bab 21 menaruhnya
dengan tangan. Baris include guard sudah hilang; bagian berikutnya
membahasnya. Dan `NULL` sudah menjadi `((void *)0)`: `NULL` juga
didefinisikan di sebuah header. Bab 26 menjelaskan artinya.

## Mengapa `dice.c` meng-include header-nya sendiri

`dice.c` tidak memanggil apa pun dari `dice.h`, tapi tetap
meng-include-nya. Dengan begitu compiler bisa membandingkan setiap
prototype dengan definisinya. Kalau keduanya suatu saat tidak cocok,
error-nya langsung muncul. Di sini `roll_die` mendapat parameter kedua
di `dice.c`, tapi header-nya masih menyebut satu:

    exercises/25/02-dice/dice.c:18:5: error: conflicting types for 'roll_die'; have 'int(int,  int)'
       18 | int roll_die(int sides, int bonus) {
          |     ^~~~~~~~
    In file included from exercises/25/02-dice/dice.c:7:
    exercises/25/02-dice/dice.h:6:5: note: previous declaration of 'roll_die' with type 'int(int)'
        6 | int roll_die(int sides);
          |     ^~~~~~~~

Note-nya menyebut di mana versi lainnya: baris 6 dari `dice.h`, *included
from* baris 7 dari `dice.c`. Tanpa `#include` itu, `dice.c` tetap
ter-compile, `main.c` ter-compile dengan prototype lama, dan program
memanggil `roll_die` dengan jumlah argumen yang salah. Tidak ada yang
memperingatkanmu. Jadi file `.c` sebuah modul selalu meng-include
header-nya sendiri.

## `"dice.h"` atau `<stdio.h>`

Kedua cara tulis itu memberi tahu preprocessor di mana harus mencari:

- **`#include "dice.h"`** mencari dulu di folder file yang berisi baris
  `#include` itu, lalu di folder sistem. Pakai tanda kutip untuk header
  buatanmu sendiri.
- **`#include <stdio.h>`** hanya mencari di folder sistem, tempat header
  standar berada. Pakai kurung sudut untuk library standar.

Folder tempat kamu menjalankan GCC tidak berpengaruh: `main.c` dan
`dice.h` ada di folder yang sama, jadi `"dice.h"` ditemukan. Dengan
kurung sudut tidak:

    exercises/25/02-dice/main.c:9:10: fatal error: dice.h: No such file or directory
        9 | #include <dice.h>
          |          ^~~~~~~~
    compilation terminated.

`fatal error` berarti GCC langsung berhenti di situ; sisa file-nya bahkan
tidak dilihat.

Di buku ini, header standar ditulis lebih dulu dalam urutan abjad, lalu
satu baris kosong, lalu header buatanmu sendiri.

::: warn
Include hanya header, jangan pernah file `.c`. `#include "dice.c"`
menempelkan definisinya ke dalam `main.c`. Kelihatannya berhasil sampai
file kedua juga meng-include-nya, lalu program gagal di-link dengan
error `multiple definition` yang ditunjukkan di bawah.
:::

## Include guard

Sebuah header ditempelkan di mana pun ia di-include. Di program yang
lebih besar, satu header sering meng-include header lain, dan header yang
sama bisa tertempel dua kali ke dalam satu file `.c`. Prototype yang
berulang diperbolehkan, tapi beberapa hal yang nanti disimpan header di
buku ini, seperti tipe struct (Bab 31), hanya boleh muncul sekali per
file. Karena itu setiap header diberi **include guard**, tiga baris yang
membuat tempelan kedua menjadi kosong:

```c
#ifndef DICE_H
#define DICE_H

// ... the contents of the header ...

#endif
```

Preprocessor membacanya seperti ini:

1. `#ifndef DICE_H`: "kalau nama `DICE_H` **belum didefinisikan**",
   pertahankan baris-baris sampai `#endif`. Kalau sudah, lewati.
2. `#define DICE_H` mendefinisikan nama itu. Nama ini tidak punya nilai;
   ia hanya ada mulai saat itu.
3. `#endif` mengakhiri bagian yang dikendalikan `#ifndef`.

Pertama kali, `DICE_H` belum didefinisikan, jadi isinya dipertahankan dan
`DICE_H` didefinisikan. Kali kedua, `#ifndef`-nya salah dan seluruh
header dilewati. Namanya adalah nama file dalam huruf kapital, dengan
`_H` untuk `.h`, jadi setiap header punya nama yang berbeda. Dua header
dengan nama guard yang sama akan saling menyembunyikan.

::: note
Banyak compiler, termasuk GCC, juga menerima satu baris di awal header
sebagai gantinya: `#pragma once`. Fungsinya sama, tapi baris ini bukan
bagian dari standar C, jadi buku ini memakai guard tiga baris.
:::

## Compile dan link

Bab 10 menyebut bahwa membuat program punya dua tahap: **compile**
mengubah C menjadi kode mesin, dan **link** menggabungkan potongannya
menjadi satu file program. Dengan satu file `.c`, kamu hampir tidak
menyadarinya. Dengan beberapa file, tahapnya jadi terlihat:

- Setiap file `.c` di-compile **sendiri-sendiri**, bersama header yang
  di-include-nya. Saat meng-compile `main.c`, GCC tidak tahu apa-apa
  tentang `dice.c`; ia hanya punya prototype dari `dice.h`. Itu cukup
  untuk memeriksa setiap pemanggilan.
- Linker lalu menggabungkan file-file hasil compile dan library C, dan
  menghubungkan setiap pemanggilan `roll_die` di `main.c` ke kode
  `roll_die` di `dice.c`.

`gcc` dengan beberapa file `.c` mengerjakan kedua tahap sekaligus. Kamu
juga bisa mengerjakannya terpisah. `-c` berarti "compile saja, jangan
link". Hasilnya sebuah **object file** dengan nama yang sama dan `.o` di
akhir, di folder tempatmu berada:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -c exercises/25/02-dice/dice.c
gcc -std=c17 -Wall -Wextra -pedantic -c exercises/25/02-dice/main.c
ls *.o
```

Output:

    dice.o  main.o

```bash
gcc -o dice main.o dice.o
./dice
```

Output:

    One six-sided die: 6
    Two six-sided dice: 12
    One twenty-sided die: 15
    Dice rolled: 4

`gcc` yang terakhir hanya me-link: ia menerima file `.o`, bukan C, jadi
tidak perlu opsi `-std` atau opsi warning. Apa gunanya? Kalau yang kamu
ubah hanya `main.c`, hanya `main.c` yang perlu di-compile ulang;
`dice.o` masih terbaru:

    gcc -std=c17 -Wall -Wextra -pedantic -c exercises/25/02-dice/main.c
    gcc -o dice main.o dice.o

Di program dengan lima puluh file, ini menghemat waktu yang nyata.
Mencatat file mana yang berubah adalah tugas alat bernama `make`, yang
diperkenalkan di Bab 40. Sampai saat itu, meng-compile semua file dengan
satu perintah sudah cukup. Hapus file `.o` kalau sudah selesai
(`rm main.o dice.o`).

## Error linker

Error dari linker terlihat berbeda dari error compiler (Bab 10): tidak
ada nomor baris, dan yang muncul nama object file, bukan nama file-mu.
Ada dua yang akan sering kamu temui.

### undefined reference: ada file yang tertinggal

Tinggalkan `dice.c` dari perintahnya:

    gcc -std=c17 -Wall -Wextra -pedantic -o dice exercises/25/02-dice/main.c

`main.c` ter-compile tanpa masalah: header-nya menjanjikan bahwa
fungsinya ada. Lalu linker tidak menemukannya:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccMIRpTz.o: in function `main':
    main.c:(.text+0x1f): undefined reference to `roll_die'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.c:(.text+0x46): undefined reference to `roll_dice'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.c:(.text+0x68): undefined reference to `roll_die'
    /usr/bin/x86_64-linux-gnu-ld.bfd: main.c:(.text+0x85): undefined reference to `dice_rolls_made'
    collect2: error: ld returned 1 exit status

`/tmp/ccMIRpTz.o` adalah object file yang dibuat GCC dari `main.c` lalu
dihapus sesudahnya; namanya berganti setiap kali dijalankan. Bacalah
begini: di fungsi `main` dari `main.c` ada pemanggilan `roll_die`, dan
tidak ada file yang mendefinisikannya. Bagian `.text+0x1f` adalah posisi
di kode mesin dan boleh diabaikan. Ada satu baris untuk setiap
pemanggilan, bukan untuk setiap fungsi.

Penyebabnya: file `.c` yang tertinggal dari perintah, fungsi yang
dideklarasikan di header tapi tidak pernah didefinisikan, atau nama yang
ejaannya berbeda di header dan di file `.c`.

### multiple definition: definisi di dalam header

Folder `exercises/25/03-multiple-definition/` sengaja tidak bisa di-link.
Header-nya berisi sebuah variabel dan satu fungsi lengkap:

```c
// Chapter 25 example: a header that defines things instead of declaring
// them. Both .c files include it, so both get a copy, and the program
// does not link. Fixing it is part of the chapter.

#ifndef SCORE_H
#define SCORE_H

#include <stdio.h>

int high_score = 0;

void add_score(int score);

void print_score(int score) {
    printf("Score: %d (high score %d)\n", score, high_score);
}

#endif
```

`main.c` dan `score.c` sama-sama meng-include-nya. Dengan perintah dari
`main.c`, setiap file ter-compile, lalu linker berhenti:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccquAWnI.o:(.bss+0x0): multiple definition of `high_score'; /tmp/ccwIya1o.o:(.bss+0x0): first defined here
    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccquAWnI.o: in function `print_score':
    score.c:(.text+0x0): multiple definition of `print_score'; /tmp/ccwIya1o.o:main.c:(.text+0x0): first defined here
    collect2: error: ld returned 1 exit status

Include guard tidak membantu di sini. Guard mencegah header tertempel dua
kali ke dalam **satu** file, tapi di sini header tertempel sekali ke
dalam **masing-masing** dari dua file. Setiap object file lalu punya
`high_score` dan `print_score` sendiri, dan linker tidak tahu mana yang
harus dipakai.

Perbaikannya adalah aturan di atas: header hanya mendeklarasikan, dan
setiap definisi berada di tepat satu file `.c`. Pindahkan isi
`print_score` dan variabelnya ke `score.c`, dan sisakan hanya
prototype-nya di header. Soal PR 3 adalah perbaikan yang sama pada
program lain.

## Menjaga sesuatu tetap privat dengan `static`

Bab 24 menunjukkan bahwa `static` di depan fungsi membuatnya privat untuk
file-nya. `dice.c` memakainya untuk fungsi pembantunya:

```c
static int at_least_two(int sides) {
```

Fungsi pembantu itu tidak ada di header, jadi `main.c` tidak bisa
memanggilnya secara tidak sengaja. Bahkan dengan prototype sendiri pun
tidak bisa: linker tidak melihat nama static di luar file-nya.

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/cc2MZoRQ.o: in function `main':
    main.c:(.text+0xe): undefined reference to `at_least_two'
    collect2: error: ld returned 1 exit status

`static` bekerja sama pada variabel di luar semua fungsi. Di `dice.c`:

```c
static int rolls_made = 0;
```

`rolls_made` hidup selama program berjalan, seperti variabel global di
Bab 24, tapi hanya `dice.c` yang bisa melihatnya. File lain membacanya
lewat `dice_rolls_made()`, dan sama sekali tidak bisa mengubahnya. Itulah
bedanya dengan variabel global: modulnya yang menentukan apa yang boleh
dilakukan file lain dengan datanya.

Nama privat punya satu keuntungan lagi. Dua file masing-masing boleh
punya fungsi pembantu `static` bernama `clamp`, dan keduanya tidak
bertabrakan. Tanpa `static`, linker akan melaporkan
`multiple definition of 'clamp'`. Jadi buat setiap fungsi dan variabel
tingkat file menjadi `static`, kecuali file lain membutuhkannya.

## Berbagi variabel dengan `extern`

C juga bisa berbagi variabel antar-file. Header-nya **mendeklarasikan**
variabel itu dengan `extern`, yang berarti "ini ada, di file lain":

```c
// dice.h
extern int rolls_made;
```

dan tepat satu file `.c` mendefinisikannya, tanpa `static`:

```c
// dice.c
int rolls_made = 0;
```

Sekarang `main.c` bisa membaca dan mengubah `rolls_made` secara
langsung. Itu juga arti `extern` di prototype `printf` di atas: prototype
fungsi sudah otomatis `extern`, jadi kebanyakan kode tidak menulis kata
itu.

Buku ini tidak memakai variabel `extern`. Variabel yang bisa diubah oleh
setiap file adalah variabel global, dengan semua masalah yang dijelaskan
Bab 24, kini tersebar di beberapa file. Variabel `static` dengan fungsi
untuk membacanya, seperti di `dice.c`, melakukan tugas yang sama dan
menjaga kendalinya di satu tempat.

## Konstanta `#define`

Include guard memakai `#define` untuk mendefinisikan nama tanpa nilai.
`#define` juga bisa memberi nama sebuah nilai. Preprocessor lalu
mengganti nama itu dengan nilainya di semua tempat sesudah baris itu,
sebelum compiler melihat kodenya. Ini `exercises/25/04-define.c`:

```c
// Chapter 25 example: #define constants next to a const variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o define exercises/25/04-define.c
// Run:     ./define

#include <stdio.h>

#define PLAYERS 3
#define SIDES 6

int main(void) {
    const int ROUNDS = 5;
    int totals[PLAYERS] = {0};

    printf("%d players, %d rounds, %d-sided die\n", PLAYERS, ROUNDS, SIDES);
    printf("totals has %zu elements\n", sizeof(totals) / sizeof(totals[0]));
    return 0;
}
```

    3 players, 5 rounds, 6-sided die
    totals has 3 elements

`gcc -E -P exercises/25/04-define.c` menunjukkan apa yang diterima
compiler:

    int main(void) {
        const int ROUNDS = 5;
        int totals[3] = {0};
        printf("%d players, %d rounds, %d-sided die\n", 3, ROUNDS, 6);
        printf("totals has %zu elements\n", sizeof(totals) / sizeof(totals[0]));
        return 0;
    }

`PLAYERS` dan `SIDES` hilang, diganti `3` dan `6`. `ROUNDS` masih ada:
ia variabel sungguhan. Baris `#define` tidak punya `=` dan tidak punya
`;`. Tanda `;` akan ikut tertempel bersama nilainya. Bayangkan file
`sides.c` dengan `#define SIDES 6;` di atas dan baris
`printf("%d\n", SIDES);` di `main`. Baris itu menjadi
`printf("%d\n", 6;);`, dan GCC melapor:

    sides.c: In function 'main':
    sides.c:3:16: error: expected ')' before ';' token
        3 | #define SIDES 6;
          |                ^
    sides.c:6:20: note: in expansion of macro 'SIDES'
        6 |     printf("%d\n", SIDES);
          |                    ^~~~~

Nama yang dibuat dengan `#define` disebut **macro**; note "in expansion
of macro" menunjuk tempat macro itu dipakai.

Jadi kapan memakai yang mana? Variabel `const` punya tipe dan mengikuti
aturan scope dari Bab 24, dan GCC bisa memeriksanya. Buku ini tetap
memakai `const` di dalam fungsi. `#define` dibutuhkan di dua tempat:

- **Ukuran array di luar fungsi**, atau ukuran array yang punya
  inisialisasi. `const int` bukan konstanta dalam arti yang dibutuhkan C
  untuk itu. Array tingkat file yang ukurannya `const int ROOM_COUNT = 4;`
  berhenti dengan `error: variably modified 'ROOM_NAMES' at file scope`,
  dan di dalam fungsi `int scores[SIZE] = {0};` dengan `const int SIZE`
  berhenti dengan `error: variable-sized object may not be initialized
  except with an empty initializer`. Dengan `#define ROOM_COUNT 4`,
  keduanya beres.
- **Konstanta di dalam header.** `const int` yang didefinisikan di header
  adalah sebuah definisi, jadi dua file `.c` yang meng-include-nya
  menghasilkan `multiple definition`. `#define` hanyalah teks, dan setiap
  file boleh memilikinya.

Petualangan Teks di akhir bagian ini memakai keduanya.

::: try-this
Compile dan jalankan `exercises/25/02-dice/` dengan perintah dari
`main.c`-nya. Lalu:

1. Tinggalkan `dice.c` dari perintahnya dan baca baris-baris
   `undefined reference`.
2. Compile `exercises/25/03-multiple-definition/` dan temukan kedua nama
   di baris-baris `multiple definition`.
3. Di `dice.h`, hapus baris `#define DICE_H`, lalu jalankan
   `gcc -E -P exercises/25/02-dice/main.c | tail -n 12`. Output-nya sama:
   guard hanya berpengaruh pada tempelan kedua. Kembalikan baris itu.
:::

## Daftar periksa untuk sebuah modul

- `nama.h`: include guard, prototype fungsi publik, konstanta `#define`
  yang dibutuhkan file lain, dan baris `#include` yang dibutuhkan
  prototype-nya sendiri (seperti `<stdbool.h>` untuk `bool`).
- `nama.c`: meng-include header-nya sendiri, mendefinisikan setiap fungsi
  yang dideklarasikan header, dan membuat semua yang lain `static`.
- Tidak ada isi fungsi dan tidak ada definisi variabel di header.
- Setiap file `.c` ada di perintah compile; file `.h` tidak.

## PR

Folder PR ada di `exercises/25/homework/`. Setiap soal adalah satu folder
dengan beberapa file; file yang harus diubah menyebutkannya di
baris-baris awalnya, dan baris `// Compile:` menyebut setiap file `.c`
yang harus diberikan ke GCC. Soal 2 dan 3 tidak bisa dibuat sampai kamu
memperbaikinya; yang lain bisa langsung di-compile dan dijalankan, dan
mencetak hasil pengganti.

::: homework
### Soal 1 — Modul suhu

Folder: `exercises/25/homework/01-temperature/`. `main.c` dan
`convert.h` sudah selesai. Tulis kedua fungsi di `convert.c`:
`celsius_to_fahrenheit` (F = C × 9 / 5 + 32) dan
`fahrenheit_to_celsius` (C = (F − 32) × 5 / 9). Programnya lalu mencetak:

    100.0 C = 212.0 F
    -40.0 C = -40.0 F
    98.6 F = 37.0 C

### Soal 2 — Tulis header-nya

Folder: `exercises/25/homework/02-write-the-header/`. `main.c` dan
`textstats.c` sudah selesai, tapi `textstats.h` hanya berisi include
guard, jadi kedua file tidak bisa di-compile. Tulis header-nya: prototype
ketiga fungsi di `textstats.c`, dan apa pun lagi yang mereka butuhkan.
Baca error pertama setiap file dengan teliti. Program yang sudah selesai
mencetak:

    vowels: 6
    words: 6
    palindrome: 1

### Soal 3 — Perbaiki link-nya

Folder: `exercises/25/homework/03-fix-the-link/`. Setiap file bisa
di-compile, tapi linker melaporkan dua error `multiple definition`.
Perbaiki file-file itu supaya program bisa di-link dan mencetak:

    Hello, Keiko!
    Hello, Budi!
    Greetings so far: 2

`main.c` tidak boleh membaca variabel penghitungnya secara langsung.
Buat penghitung itu privat untuk `greet.c`, dan tambahkan fungsi
`greeting_count()` yang mengembalikannya.

### Soal 4 — Modul penghitung

Folder: `exercises/25/homework/04-counter/`. Tulis keempat fungsi di
`counter.c`: `counter_add`, `counter_total`, `counter_count`, dan
`counter_reset`. Total berjalan dan jumlahnya disimpan di dua variabel di
luar fungsi, yang hanya boleh dilihat `counter.c`. Programnya lalu
mencetak:

    total 15, count 3
    total 0, count 0
    total 10, count 1

### Tantangan — Pecah sebuah program

Folder: `exercises/25/homework/05-split/`. `scores.c` adalah program yang
berjalan dengan lima fungsi dalam satu file. Pecah menjadi `stats.h`,
`stats.c`, dan `main.c` di folder yang sama. Hanya fungsi yang dipanggil
`main` yang masuk ke header; fungsi pembantu yang hanya dipakai `stats.c`
menjadi `static`. Compile file-file baru itu dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/25/homework/05-split/main.c exercises/25/homework/05-split/stats.c

Output-nya harus tetap sama seperti sebelum dipecah:

    Scores: 72 95 64 88 81
    Lowest 64, highest 95
    Average 80.0
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](25-headers-and-source-files-solutions.html).
