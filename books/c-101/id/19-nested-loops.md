# 19. Nested loop

Blok sebuah loop bisa berisi kode apa saja, termasuk loop lain. Itulah
**nested loop**: loop dalam menjalankan semua putarannya di *setiap*
putaran loop luar. Apa pun yang punya baris dan kolom, seperti grid,
tabel, atau bentuk dari karakter, dibuat dengan cara ini.

## Loop di dalam loop

Ini `exercises/19/01-pairs.c`:

```c
// Chapter 19 example: a loop inside a loop.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o pairs exercises/19/01-pairs.c
// Run:     ./pairs

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 2; col++) {
            printf("row %d, col %d\n", row, col);
        }
    }
    return 0;
}
```

Output:

    row 1, col 1
    row 1, col 2
    row 2, col 1
    row 2, col 2
    row 3, col 1
    row 3, col 2

Ikuti urutannya:

1. Loop luar dimulai: `row` bernilai 1.
2. Loop dalam berjalan sampai selesai: `col` bernilai 1, lalu 2. Dua
   baris.
3. Loop dalam sudah selesai, jadi putaran luar berakhir. `row++` membuat
   `row` bernilai 2, dan loop dalam dimulai lagi *dari awal*:
   `int col = 1` dijalankan lagi.
4. Sama untuk `row` 3. Lalu `row` menjadi 4, `row <= 3` salah, dan
   semuanya berakhir.

`printf` di dalam berjalan 3 × 2 = 6 kali. Counter dalam berubah paling
cepat, seperti digit terakhir sebuah penghitung atau menit di jam;
counter luar baru berubah saat loop dalam selesai.

::: try-this
Sebelum menjalankannya, tulis output `exercises/19/01-pairs.c` kalau
kedua baris `for` ditukar, sehingga `col` menjadi loop luar. Lalu tukar
keduanya dan periksa.
:::

## Membangun grid baris demi baris

Terminal mencetak dari kiri ke kanan, dari atas ke bawah. Ia tidak bisa
kembali naik satu baris. Jadi grid dicetak satu baris setiap kali: loop
luar memilih barisnya, loop dalam mencetak karakter-karakter baris itu,
dan satu baris baru setelah loop dalam mengakhirinya. Ini
`exercises/19/02-grid.c`:

```c
// Chapter 19 example: a rectangle of stars, one row at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/19/02-grid.c
// Run:     ./grid

#include <stdio.h>

int main(void) {
    const int WIDTH = 6;
    const int HEIGHT = 3;

    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= WIDTH; col++) {
            printf("*");
        }
        printf("\n");           // end of the row
    }
    return 0;
}
```

Output:

    ******
    ******
    ******

Letak `printf("\n")` menentukan bentuknya:

- **Di dalam loop dalam**: setiap bintang mendapat barisnya sendiri, 18
  baris berisi satu bintang.
- **Setelah loop dalam, di dalam loop luar** (seperti di atas): satu
  baris baru per baris.
- **Setelah kedua loop**: ke-18 bintang berada di satu baris.

## Memberi nama counter

`row` dan `col` mengatakan untuk apa setiap counter. `i` dan `j` juga
umum, asalkan kedua loop memakai variabel yang **berbeda**. Memakai satu
variabel bersama adalah bug yang ter-compile tanpa warning:

```c
int i = 0;
for (i = 1; i <= 3; i++) {
    for (i = 1; i <= 4; i++) {
        printf("*");
    }
    printf("\n");
}
```

Output:

    ****

Satu baris, bukan tiga. Loop dalam berakhir dengan `i` bernilai 5;
langkah luar membuatnya 6, dan `6 <= 3` salah. Kedua loop menghitung
dengan variabel yang sama.

Mendeklarasikan `int i` kedua di `for` dalam itu sah: `i` dalam adalah
variabel baru yang menyembunyikan `i` luar sampai loop dalam berakhir.
GCC tidak memberi warning untuk ini dengan flag yang dipakai buku ini
(flag tambahan `-Wshadow` memberikannya), tapi di dalam loop dalam,
hitungan luar sekarang tidak bisa dijangkau. Pakai dua nama.

## Tabel perkalian

Tabel adalah grid berisi angka. `exercises/19/03-times-table.c` mencetak
baris judul, sebuah garis, lalu satu baris per angka:

```c
// Chapter 19 example: a multiplication table with a header row.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o times exercises/19/03-times-table.c
// Run:     ./times

#include <stdio.h>

int main(void) {
    const int SIZE = 9;

    // Header row: the numbers along the top.
    printf("   |");
    for (int col = 1; col <= SIZE; col++) {
        printf("%4d", col);
    }
    printf("\n");

    // A line under the header: 4 characters + 4 per column.
    for (int i = 0; i < 4 + 4 * SIZE; i++) {
        printf("-");
    }
    printf("\n");

    // One row per number, with the number at the start.
    for (int row = 1; row <= SIZE; row++) {
        printf("%2d |", row);
        for (int col = 1; col <= SIZE; col++) {
            printf("%4d", row * col);
        }
        printf("\n");
    }
    return 0;
}
```

Output:

       |   1   2   3   4   5   6   7   8   9
    ----------------------------------------
     1 |   1   2   3   4   5   6   7   8   9
     2 |   2   4   6   8  10  12  14  16  18
     3 |   3   6   9  12  15  18  21  24  27
     4 |   4   8  12  16  20  24  28  32  36
     5 |   5  10  15  20  25  30  35  40  45
     6 |   6  12  18  24  30  36  42  48  54
     7 |   7  14  21  28  35  42  49  56  63
     8 |   8  16  24  32  40  48  56  64  72
     9 |   9  18  27  36  45  54  63  72  81

Yang perlu diperhatikan:

- **`%4d`** (Bab 09) mencetak setiap angka selebar 4 karakter, rata
  kanan, jadi kolom-kolomnya sejajar entah angkanya satu digit atau dua.
- **Setiap baris diawali label.** `printf("%2d |", row)` berjalan sekali
  per baris, sebelum loop dalam, dan baris barunya berjalan sekali per
  baris, setelahnya. Kode di blok luar berjalan sekali per baris; kode di
  blok dalam berjalan sekali per sel.
- **Tidak setiap loop di sini bersarang.** Judul dan garisnya adalah loop
  tunggal yang berjalan sebelum tabel. Hanya isi tabelnya yang butuh dua.
- **`SIZE` dipakai di mana-mana.** Ubah menjadi 5 dan judul, garis, serta
  tabelnya mengecil bersama-sama.

::: try-this
Ubah `SIZE` di `exercises/19/03-times-table.c` menjadi 12. Tabelnya
tetap sejajar. Lalu ubah menjadi 32 dan lihat baris-baris terakhirnya:
angka mana yang merusak kolomnya, dan apa yang akan kamu ubah untuk
memperbaikinya?
:::

## Segitiga: loop dalam bergantung pada baris

Loop dalam tidak harus menjalankan jumlah putaran yang sama setiap kali.
Kalau kondisinya memakai counter luar, setiap baris bisa punya panjang
yang berbeda. Ini bagian pertama `exercises/19/04-triangles.c`:

```c
const int HEIGHT = 4;

// Row 1 has 1 star, row 2 has 2, and so on.
for (int row = 1; row <= HEIGHT; row++) {
    for (int col = 1; col <= row; col++) {
        printf("*");
    }
    printf("\n");
}
```

Output:

    *
    **
    ***
    ****

Satu-satunya perubahan dari persegi panjang adalah `col <= row`, bukan
`col <= WIDTH`. Di baris 1 loop dalam berjalan sekali; di baris 4, empat
kali.

Menghitung mundur di loop luar membalik segitiganya:

```c
for (int row = HEIGHT; row >= 1; row--) {
    for (int col = 1; col <= row; col++) {
        printf("*");
    }
    printf("\n");
}
```

    ****
    ***
    **
    *

Supaya miring ke arah lain, setiap baris butuh spasi sebelum
bintangnya: 3 spasi dan 1 bintang, lalu 2 dan 2, lalu 1 dan 3, lalu 0
dan 4. Spasinya `HEIGHT - row`, bintangnya `row`. Itu dua loop dalam,
satu setelah yang lain, di dalam loop luar yang sama:

```c
for (int row = 1; row <= HEIGHT; row++) {
    for (int col = 1; col <= HEIGHT - row; col++) {
        printf(" ");
    }
    for (int col = 1; col <= row; col++) {
        printf("*");
    }
    printf("\n");
}
```

       *
      **
     ***
    ****

Kedua loop dalam boleh memakai nama `col`: setiap `int col` milik
loop-nya sendiri, dan yang pertama sudah hilang sebelum yang kedua
dimulai.

Cara merancang bentuk apa pun seperti ini: tulis, untuk setiap baris,
berapa banyak setiap karakternya. Lalu cari aturan yang mengubah nomor
baris menjadi jumlah-jumlah itu. Aturan itu masuk ke kondisi loop dalam.

::: try-this
Di `exercises/19/04-triangles.c`, ubah `HEIGHT` menjadi 6. Lalu buat
segitiga yang miring ke kanan dua kali lebih lebar, sehingga baris 1
punya 2 bintang dan baris 6 punya 12. Dua kondisi mana yang berubah?
:::

## `break` hanya keluar dari loop dalam

`break` (Bab 18) keluar dari loop tempatnya berada, dan hanya itu. Di
nested loop, `break` di loop dalam mengakhiri loop dalam; loop luar
lanjut dengan putaran berikutnya. `exercises/19/05-break-inner.c` mencari
bilangan `a` dan `b` dari 1 sampai 9 dengan `a * b == 12`:

```c
for (int a = 1; a <= 9; a++) {
    for (int b = 1; b <= 9; b++) {
        if (a * b == 12) {
            printf("%d x %d\n", a, b);
            break;
        }
    }
}
```

    2 x 6
    3 x 4
    4 x 3
    6 x 2

Untuk setiap `a`, `break` menghentikan pencarian `b` begitu satu
ditemukan, dan loop luar pindah ke `a` berikutnya. Kalau itu yang kamu
mau, bagus. Kalau kamu hanya mau pasangan pertama, loop luar juga harus
disuruh berhenti. Pakai sebuah `bool` yang bisa dilihat kedua loop, dan
periksa di kondisi luar:

```c
bool found = false;
for (int a = 1; a <= 9 && !found; a++) {
    for (int b = 1; b <= 9; b++) {
        if (a * b == 12) {
            printf("%d x %d\n", a, b);
            found = true;
            break;
        }
    }
}
```

    2 x 6

`break` mengakhiri loop dalam. Lalu langkah luar berjalan, `a++`, dan
kondisi luar diperiksa: `!found` sekarang salah, jadi loop luar juga
berakhir. `continue` bekerja dengan cara yang sama: ia lompat ke putaran
berikutnya dari loop tempatnya berada, yaitu loop dalam.

Begitu kamu menulis fungsimu sendiri (Bab 21), `return` memberi jalan
keluar lain: ia keluar dari fungsi itu, dan dari setiap loop di
dalamnya, sekaligus.

## Nested loop pada string

Counter luar juga bisa berupa posisi di sebuah string. Di
`exercises/19/06-staircase.c`, loop luar menelusuri posisi-posisi sebuah
kata, dan loop dalam mencetak kata itu dari awal sampai posisi tersebut:

```c
// Chapter 19 example: nested loops over the characters of a string.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o staircase exercises/19/06-staircase.c
// Run:     ./staircase

#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // Row 0 prints word[0], row 1 prints word[0] and word[1], ...
    for (size_t row = 0; word[row] != '\0'; row++) {
        for (size_t col = 0; col <= row; col++) {
            printf("%c", word[col]);
        }
        printf("\n");
    }
    return 0;
}
```

    Word: Keiko
    K
    Ke
    Kei
    Keik
    Keiko

Ini segitiga lagi, dengan huruf alih-alih bintang. Loop luar berhenti di
`'\0'` (Bab 18), jadi jumlah barisnya sama dengan panjang kata. Loop
dalam tidak pernah melewati `row`, jadi ia juga tidak pernah membaca
`'\0'`. Kedua counter bertipe `size_t`, karena keduanya posisi.

## Berapa kali blok dalam berjalan?

Kalikan. Loop luar 3 putaran yang membungkus loop dalam 2 putaran
menjalankan blok dalam 3 × 2 = 6 kali. Untuk segitiga, loop dalam
berjalan 1, 2, 3, ... sampai `n` kali, yang jumlahnya kira-kira setengah
dari `n × n`. `exercises/19/07-count-runs.c` menghitung putarannya untuk
persegi dan segitiga berukuran `n`:

```c
long long square = 0;
for (int row = 1; row <= n; row++) {
    for (int col = 1; col <= n; col++) {
        square++;
    }
}
```

Versi segitiganya sama dengan `col <= row`. Hitungannya bertipe
`long long` (Bab 12), karena nilainya menjadi besar:

    n: 10
    Square:   100 runs
    Triangle: 55 runs

    n: 1000
    Square:   1000000 runs
    Triangle: 500500 runs

Ukuran sepuluh kali lipat memberi pekerjaan seratus kali lipat. Di
komputer yang dipakai untuk menulis buku ini, `n` sebesar 10000 (100
juta putaran) butuh sekitar seperempat detik, dan `n` sebesar 100000
(10 miliar putaran) sekitar setengah menit, untuk loop yang tidak
melakukan apa-apa selain menghitung. Dengan loop ketiga di dalamnya,
1000 × 1000 × 1000 sudah satu miliar.

Semua ini tidak penting untuk tabel 9 × 9. Ini penting saat ukurannya
datang dari pengguna atau dari file: sebelum menaruh loop di dalam loop,
kalikan ukuran terbesar yang kamu perkirakan, dan lihat apakah angkanya
masuk akal.

## PR

File PR ada di `exercises/19/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Soal 1, 2, 3, dan Tantangan mencetak satu
baris pengganti, yang kamu ganti dengan kodemu sendiri. Soal 4 adalah
program yang berjalan tapi punya bug untuk diperbaiki.

::: homework
### Soal 1 — Persegi panjang

Buka `exercises/19/homework/01-rectangle.c`. Program ini membaca lebar
dan tinggi dari satu baris. Cetak persegi panjang dari `#` selebar dan
setinggi itu. Untuk `5 3`:

    #####
    #####
    #####

### Soal 2 — Koordinat

Buka `exercises/19/homework/02-coordinates.c`. Cetak setiap pasangan
`(row,col)` untuk `row` dan `col` dari 1 sampai 3, satu baris grid per
baris:

    (1,1) (1,2) (1,3)
    (2,1) (2,2) (2,3)
    (3,1) (3,2) (3,3)

### Soal 3 — Segitiga angka

Buka `exercises/19/homework/03-number-triangle.c`. Cetak segitiga ini,
dengan satu spasi di antara angka-angkanya dan tanpa spasi setelah angka
terakhir:

    1
    1 2
    1 2 3
    1 2 3 4
    1 2 3 4 5

### Soal 4 — Cuma satu baris

Buka `exercises/19/homework/04-one-row-only.c`. Program ini seharusnya
mencetak blok titik selebar 4 dan setinggi 3, tapi hanya mencetak satu
baris. Telusuri counter-nya dengan tangan untuk mencari tahu sebabnya,
lalu perbaiki, dengan `row` dan `col` sebagai nama counter-nya.

### Tantangan — Kotak berlubang

Buka `exercises/19/homework/05-hollow-box.c`. Program ini membaca sebuah
ukuran. Cetak persegi berukuran itu yang hanya tepinya berupa `#` dan
bagian dalamnya spasi. Untuk ukuran 5:

    #####
    #   #
    #   #
    #   #
    #####

Ukuran 1 mencetak satu `#`; ukuran 0 atau kurang tidak mencetak apa-apa.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](19-nested-loops-solutions.html).
