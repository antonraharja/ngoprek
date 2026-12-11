# 14. Bekerja dengan teks — Solusi PR

File solusi `.c` ada di `exercises/14/homework/solutions/`.

## Soal 1 — Nama lengkap

**Soal.** Gabungkan dua nama ke satu array dengan `snprintf`, lalu cetak
beserta panjangnya.

**Cara berpikir.** Tulis hasilnya sebagai format string: nama depan,
spasi, nama belakang, jadi `"%s %s"`. Array-nya ditulis pertama, lalu
ukurannya sebagai `sizeof(full)`, lalu format dan kedua nama. `strlen`
menghitung hasilnya, termasuk spasinya.

**Solusi yang dikerjakan.**

```c
// Homework 14, problem 1 -- solution.
//
// One snprintf call joins the two names with a space between them,
// and never writes past the end of full.

#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "Keiko";
    char last[] = "Tanaka";
    char full[32] = "";

    snprintf(full, sizeof(full), "%s %s", first, last);
    printf("%s (%zu characters)\n", full, strlen(full));
    return 0;
}
```

Output:

    Keiko Tanaka (12 characters)

**Kesalahan umum.**

- Lupa spasi di format: `"%s%s"` memberi `KeikoTanaka`.
- Memakai `strcpy` dan `strcat`. Hasilnya benar di sini, tapi butuh tiga
  panggilan (salin, tambah spasi, tambah nama belakang), dan tidak satu
  pun memeriksa ukuran `full`.
- Memberikan `sizeof(first)` sebagai ukuran. Itu ukuran array yang salah,
  6, dan namanya terpotong menjadi `Keiko`.

## Soal 2 — Label nama

**Soal.** Salin nama panjang ke array kecil dan laporkan berapa banyak
yang tersimpan.

**Cara berpikir.** Tempat untuk 7 huruf berarti 8 `char`, karena ada
`'\0'`; starter-nya mendeklarasikan `tag[8]`. `snprintf` dengan `"%s"`
menyalin yang muat. Hasilnya adalah panjang teks utuh, 11, dan
`strlen(tag)` adalah panjang yang tersimpan, 7.

**Solusi yang dikerjakan.**

```c
// Homework 14, problem 2 -- solution.
//
// tag holds 8 chars: 7 letters and the '\0'. snprintf keeps what fits
// and returns the length the whole text would have had.

#include <stdio.h>
#include <string.h>

int main(void) {
    char long_name[] = "Christopher";
    char tag[8] = "";

    int wanted = snprintf(tag, sizeof(tag), "%s", long_name);
    puts(tag);
    printf("wanted %d, kept %zu\n", wanted, strlen(tag));
    return 0;
}
```

Output:

    Christo
    wanted 11, kept 7

**Kesalahan umum.**

- Mencetak `sizeof(tag)` sebagai panjang yang tersimpan. Itu 8, ukuran
  array-nya, bukan panjang teks di dalamnya.
- Mencetak `wanted` dengan `%zu`. `snprintf` mengembalikan `int`, jadi
  `%d`; `strlen` mengembalikan ukuran, jadi `%zu`.
- Memakai `strcpy(tag, long_name)`. Fungsi itu menulis 12 `char` ke 8
  tempat. GCC tidak memberi warning di sini, karena namanya ada di sebuah
  variabel.

## Soal 3 — Sebelum atau sesudah

**Soal.** Tebak, lalu cetak, tiga hasil `strcmp`.

**Cara berpikir.** `strcmp` melihat posisi pertama di mana kedua string
berbeda. `cat` dan `cat` tidak pernah berbeda, jadi 0. `bat` dan `cat`
berbeda di posisi 0: `'b'` (98) lebih kecil dari `'c'` (99), jadi `bat`
datang lebih dulu dan hasilnya negatif. `dog` dan `cat` juga berbeda di
posisi 0, `'d'` lebih besar dari `'c'`, jadi hasilnya positif.

**Solusi yang dikerjakan.**

```c
// Homework 14, problem 3 -- solution.
//
// Predictions:
//   cat vs cat: zero, the strings are equal.
//   bat vs cat: negative, 'b' comes before 'c'.
//   dog vs cat: positive, 'd' comes after 'c'.

#include <stdio.h>
#include <string.h>

int main(void) {
    char cat[] = "cat";
    char cat2[] = "cat";
    char bat[] = "bat";
    char dog[] = "dog";

    printf("cat vs cat: %d\n", strcmp(cat, cat2));
    printf("bat vs cat: %d\n", strcmp(bat, cat));
    printf("dog vs cat: %d\n", strcmp(dog, cat));
    return 0;
}
```

Output:

    cat vs cat: 0
    bat vs cat: -1
    dog vs cat: 1

**Kesalahan umum.**

- Membaca hasilnya sebagai "benar atau salah". 0 berarti *sama*, kebalikan
  dari yang banyak orang harapkan dari sebuah 0.
- Mengharapkan selalu -1 atau 1. Di sini huruf yang berbeda berjarak satu
  kode, jadi itulah yang tercetak, tapi yang dijanjikan hanya tandanya.
  Dengan `"ant"` sebagai ganti `"bat"`, Linux mencetak -2.
- Menukar argument-nya. `strcmp(cat, bat)` positif: tandanya menjelaskan
  argument pertama dibandingkan dengan argument kedua.

## Soal 4 — Harga dari teks

**Soal.** Ubah dua potong teks menjadi angka dan hitung dengannya.

**Cara berpikir.** Jumlahnya bilangan bulat, jadi `atoi` ke sebuah `int`.
Harganya punya titik desimal, jadi `atof` ke sebuah `double`. Setelah itu
keduanya angka biasa. `qty * price` mencampur `int` dan `double`, dan
hasilnya `double` (Bab 12), dicetak dengan `%.2f`.

**Solusi yang dikerjakan.**

```c
// Homework 14, problem 4 -- solution.
//
// atoi turns "4" into the int 4, atof turns "3.50" into the double
// 3.5. After that they are ordinary numbers.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char qty_text[] = "4";
    char price_text[] = "3.50";

    int qty = atoi(qty_text);
    double price = atof(price_text);

    printf("%d x %.2f = %.2f\n", qty, price, qty * price);
    return 0;
}
```

Output:

    4 x 3.50 = 14.00

**Kesalahan umum.**

- Memakai `atoi` untuk harga. Fungsi itu berhenti di `.` dan memberi 3,
  jadi barisnya menjadi `4 x 3.00 = 12.00`.
- Lupa `#include <stdlib.h>`. GCC melaporkan `implicit declaration of
  function 'atoi'`, pesan dari Bab 10.
- Mengalikan teksnya: `qty_text * 4` bukan perhitungan angka, dan GCC
  berhenti dengan error.

## Tantangan — Kode badge

**Soal.** Bangun `KEI-042` dari `"keiko"` dan 42 dengan satu panggilan
`snprintf`.

**Cara berpikir.** Pecah hasilnya menjadi bagian-bagian: tiga huruf,
tanda hubung, tiga digit. Hurufnya adalah posisi 0, 1, dan 2 dari
`first`, masing-masing lewat `toupper` dan dicetak dengan `%c`. Tanda
hubungnya teks biasa di format. Angkanya butuh lebar 3 yang diisi nol,
`%03d`. Jadi formatnya `"%c%c%c-%03d"` dengan empat nilai.

**Solusi yang dikerjakan.**

```c
// Homework 14, challenge -- solution.
//
// toupper on positions 0, 1 and 2 gives the three letters; %c prints
// each one. %03d pads the number with zeros to three digits.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "keiko";
    int number = 42;
    char badge[16] = "";

    snprintf(badge, sizeof(badge), "%c%c%c-%03d",
             toupper(first[0]), toupper(first[1]), toupper(first[2]), number);
    printf("%s (%zu characters)\n", badge, strlen(badge));
    return 0;
}
```

Output:

    KEI-042 (7 characters)

Dengan `"amara"` dan 7, program mencetak `AMA-007 (7 characters)`.

**Kesalahan umum.**

- Memakai `%3d` alih-alih `%03d`. Angkanya diisi spasi: `KEI- 42`.
- Memakai `%s` untuk `toupper(...)`. `toupper` memberi satu karakter, jadi
  penandanya `%c`; GCC memberi warning tentang ketidakcocokan itu.
- Mengkapitalkan `first` lebih dulu, posisi demi posisi, lalu mencetak
  dengan `%s`. Itu mencetak seluruh nama, `KEIKO-042`, bukan tiga huruf.

## Selesai?

Sekarang kamu bisa menyalin, menggabungkan, membandingkan, dan membangun
teks, serta berpindah antara teks dan angka. Bab berikutnya, **Mendapatkan
input**, membaca teks yang diketik pengguna, di mana pemeriksaan ukuran
dari bab ini mulai benar-benar penting.
