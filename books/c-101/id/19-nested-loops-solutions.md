# 19. Nested loop — Solusi PR

File solusi `.c` ada di `exercises/19/homework/solutions/`.

## Soal 1 — Persegi panjang

**Soal.** Cetak persegi panjang dari `#` dengan lebar dan tinggi yang
diketik pengguna.

**Cara berpikir.** Ini `exercises/19/02-grid.c` dengan ukuran yang
dibaca, bukan tetap. Loop luar menghitung baris sampai `height`, loop
dalam mencetak `width` karakter, dan baris barunya datang setelah loop
dalam, sekali per baris.

**Solusi yang dikerjakan.**

```c
// Homework 19, problem 1 -- solution.
//
// The outer loop counts rows, the inner loop prints one row of #.
// The newline goes after the inner loop, once per row.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    for (int row = 1; row <= height; row++) {
        for (int col = 1; col <= width; col++) {
            printf("#");
        }
        printf("\n");
    }
    return 0;
}
```

Dengan mengetik `5 3`, output-nya:

    Width and height: 5 3
    #####
    #####
    #####

**Kesalahan umum.**

- Menukar kedua ukuran: `row <= width` dan `col <= height`. Untuk `5 3`
  hasilnya 5 baris berisi 3. Loop luar adalah barisnya, jadi batasnya
  tinggi.
- Menaruh `printf("\n")` di dalam loop dalam. Setiap `#` jatuh di
  barisnya sendiri.
- Menaruhnya setelah kedua loop. Ke-15 karakter berakhir di satu baris.

## Soal 2 — Koordinat

**Soal.** Cetak setiap pasangan `(row,col)` dari 1 sampai 3, satu baris
grid per baris.

**Cara berpikir.** Sembilan pasangan dalam tiga baris berisi tiga: loop
luar untuk barisnya, loop dalam untuk tiga pasangan di baris itu.
`printf` di dalam mencetak satu pasangan dan satu spasi, dengan kedua
counter sebagai nilainya.

**Solusi yang dikerjakan.**

```c
// Homework 19, problem 2 -- solution.
//
// The inner loop prints the three pairs of one row; the outer loop
// moves to the next row and ends each one with a newline.

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 3; col++) {
            printf("(%d,%d) ", row, col);
        }
        printf("\n");
    }
    return 0;
}
```

Output:

    (1,1) (1,2) (1,3)
    (2,1) (2,2) (2,3)
    (3,1) (3,2) (3,3)

**Kesalahan umum.**

- Mencetak `(col,row)`. Baris pertama menjadi `(1,1) (2,1) (3,1)`.
  Urutan nilai di `printf` yang menentukan apa yang tercetak, bukan
  urutan loop-nya.
- Mencetak `row` dua kali. Penyebab biasanya adalah menyalin baris dan
  lupa mengganti nama; output-nya langsung menunjukkannya.

## Soal 3 — Segitiga angka

**Soal.** Cetak baris `1`, `1 2`, ... `1 2 3 4 5`, dengan satu spasi di
antara angka-angkanya.

**Cara berpikir.** Bentuknya adalah segitiga dari
`exercises/19/04-triangles.c`: loop dalam berjalan sampai `row`. Alih-alih
bintang, cetak counter dalam. Untuk spasinya, pakai trik dari PR 18,
soal 3: spasi ditaruh di depan setiap angka kecuali yang pertama, jadi
cetak saat `col > 1`.

**Solusi yang dikerjakan.**

```c
// Homework 19, problem 3 -- solution.
//
// The inner loop runs up to row, so each row is one number longer.
// The space goes in front of every number except the first.

#include <stdio.h>

int main(void) {
    const int HEIGHT = 5;

    for (int row = 1; row <= HEIGHT; row++) {
        for (int col = 1; col <= row; col++) {
            if (col > 1) {
                printf(" ");
            }
            printf("%d", col);
        }
        printf("\n");
    }
    return 0;
}
```

Output:

    1
    1 2
    1 2 3
    1 2 3 4
    1 2 3 4 5

**Kesalahan umum.**

- Mencetak `row` alih-alih `col`. Setiap baris mengulang angkanya
  sendiri: `2 2`, `3 3 3`, dan seterusnya.
- `col < row`. Baris pertama kosong, dan baris terakhir berhenti di `4`.
- `printf("%d ", col)` dengan spasi setelah angka. Output-nya terlihat
  sama, tapi setiap baris diakhiri spasi, yang diminta untuk dihindari.

## Soal 4 — Cuma satu baris

**Soal.** Blok titik selebar 4 dan setinggi 3 hanya mencetak satu baris.

**Cara berpikir.** Telusuri `i`. Loop luar mengisinya dengan 1. Loop
dalam mengisinya dengan 1 lagi dan menghitungnya naik sampai 4, sambil
mencetak empat titik; ia berakhir saat `i` bernilai 5. Baris baru
tercetak. Sekarang langkah luar berjalan: `i++` membuat `i` bernilai 6,
dan kondisi luar `6 <= 3` salah. Loop luar selesai setelah satu baris.
Kedua loop mengubah variabel yang sama, jadi loop dalam merusak hitungan
loop luar. Setiap loop butuh counter-nya sendiri, yang dideklarasikan di
`for`-nya sendiri.

**Solusi yang dikerjakan.**

```c
// Homework 19, problem 4 -- solution.
//
// Both loops used the same i. After the first row the inner loop left
// i at 5, the outer i++ made it 6, and 6 <= 3 was false, so the outer
// loop ended. Each loop needs its own counter.

#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 4; col++) {
            printf(".");
        }
        printf("\n");
    }
    return 0;
}
```

Output:

    ....
    ....
    ....

**Kesalahan umum.**

- Hanya mengganti nama counter loop dalam di kondisinya, seperti
  `for (i = 1; col <= 4; i++)`. GCC berhenti dengan `'col' undeclared`.
  Ubah ketiga bagian header-nya.
- Membiarkan baris `int i = 0;` di atas. Tidak merusak apa-apa, tapi
  tidak ada lagi yang memakainya. GCC dengan `-Wall` memberi warning
  `unused variable 'i'`.

## Tantangan — Kotak berlubang

**Soal.** Persegi dari `#` dengan bagian dalam yang kosong.

**Cara berpikir.** Jangan mencoba mencetak "garis atas", "sisi-sisi",
dan "garis bawah" sebagai bagian terpisah. Pakai satu nested loop yang
mengunjungi setiap posisi, seperti untuk persegi penuh, dan tentukan
untuk setiap posisi karakter apa yang didapatnya. Sebuah posisi ada di
tepi kalau berada di baris pertama atau terakhir, atau di kolom pertama
atau terakhir:

    row == 1 || row == size || col == 1 || col == size

Itu kondisi bernama dengan `||` (Bab 17). Semua yang tidak di tepi
mencetak spasi.

Periksa kasus-kasus ujungnya dengan menelusurinya: untuk ukuran 1,
satu-satunya posisi ada di baris pertama, jadi tercetak `#`. Untuk
ukuran 2, setiap posisi ada di tepi, jadi tercetak persegi penuh 2 × 2.
Untuk ukuran 0, `row <= 0` langsung salah, dan tidak ada yang tercetak.

**Solusi yang dikerjakan.**

```c
// Homework 19, challenge -- solution.
//
// Every position gets one character. It is on the border when it is in
// the first or last row, or the first or last column; everything else
// is inside.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Size: ");
    fgets(line, sizeof line, stdin);
    int size = atoi(line);

    for (int row = 1; row <= size; row++) {
        for (int col = 1; col <= size; col++) {
            bool on_border = row == 1 || row == size || col == 1 || col == size;
            if (on_border) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}
```

Dengan mengetik `5`, output-nya:

    Size: 5
    #####
    #   #
    #   #
    #   #
    #####

**Kesalahan umum.**

- Menggabungkan tes baris dan tes kolom dengan `&&`:
  `(row == 1 || row == size) && (col == 1 || col == size)`. Sebuah
  posisi lalu hanya dianggap tepi kalau ada di baris tepi *dan* kolom
  tepi: hanya keempat sudutnya yang mencetak `#`.
- Tidak mencetak apa-apa untuk posisi di dalam. `#` sisi kanan lalu
  bergeser ke kiri, tepat di sebelah sisi kiri, dan kotaknya runtuh:
  `##` di baris-baris tengah.
- Memeriksa `row == 0` atau `col == size + 1`. Dengan counter dari 1
  sampai `size`, baris pertama adalah 1 dan yang terakhir `size`.

## Selesai?

Sekarang kamu bisa menaruh loop di dalam loop untuk mencetak grid, tabel,
dan bentuk, dan kamu tahu bahwa `break` hanya keluar dari loop tempatnya
berada. Bab berikutnya, **Pola loop**, mengumpulkan tugas-tugas yang
paling sering dikerjakan loop: menghitung, menjumlahkan, mencari nilai
terkecil dan terbesar, mencari, dan menyusun teks.
