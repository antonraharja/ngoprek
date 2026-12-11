# 12. Angka dan matematika — Solusi PR

File solusi `.c` ada di `exercises/12/homework/solutions/`.

## Soal 1 — Dompet

**Soal.** Terapkan tiga perubahan pada `gold` dengan compound assignment dan
cetak setelah setiap perubahan.

**Cara berpikir.** Setiap perubahan adalah satu baris yang memperbarui `gold`,
diikuti satu `printf`. Menemukan 40 berarti menambah, jadi `+=`. Membeli
berarti mengurangi, jadi `-=`. Menggandakan berarti mengalikan, jadi `*=`.
Setiap baris bekerja dengan nilai yang ditinggalkan baris sebelumnya: 100,
140, 115, 230.

**Solusi yang dikerjakan.**

```c
// Homework 12, problem 1 -- solution.
//
// Each compound assignment updates gold in place: gold += 40 is short
// for gold = gold + 40.

#include <stdio.h>

int main(void) {
    int gold = 100;

    printf("Start: %d\n", gold);

    gold += 40;
    printf("Found 40: %d\n", gold);

    gold -= 25;
    printf("Bought a sword: %d\n", gold);

    gold *= 2;
    printf("Doubled: %d\n", gold);
    return 0;
}
```

Output:

    Start: 100
    Found 40: 140
    Bought a sword: 115
    Doubled: 230

**Kesalahan umum.**

- `gold + 40;` tanpa `=`. Baris ini menghitung 140 lalu membuangnya; `gold`
  tetap 100. GCC memberi warning `statement with no effect`.
- Menulis `gold =+ 40;`. Itu sama dengan `gold = +40;`, yang mengisi `gold`
  dengan 40. `=` datang di urutan kedua: `+=`.

## Soal 2 — Rata-rata

**Soal.** Cetak rata-rata tiga nilai `int` dengan dua desimal.

**Cara berpikir.** Rata-rata adalah jumlah dibagi banyaknya. Jumlahnya,
`7 + 8 + 8`, adalah `23`, sebuah `int`. `23 / 3` dengan dua nilai `int` adalah
`7`, dan `.67`-nya hilang sebelum apa pun disimpan. Cast jumlahnya ke `double`
menjadikannya pembagian desimal: `23.0 / 3` adalah `7.666...`, yang dibulatkan
`%.2f` menjadi `7.67`.

**Solusi yang dikerjakan.**

```c
// Homework 12, problem 2 -- solution.
//
// The sum of three ints is an int, and int / int drops the decimals.
// Casting the sum to double makes the division a decimal division.

#include <stdio.h>

int main(void) {
    int first = 7;
    int second = 8;
    int third = 8;

    printf("Scores: %d %d %d\n", first, second, third);

    int sum = first + second + third;
    double average = (double)sum / 3;
    printf("Average: %.2f\n", average);
    return 0;
}
```

Output:

    Scores: 7 8 8
    Average: 7.67

`sum / 3.0` juga bisa: satu nilai `double` di pembagian itu sudah cukup.

**Kesalahan umum.**

- `double average = sum / 3;`. Mencetak `7.00`. Menyimpan hasilnya di
  `double` sudah terlambat.
- `(double)(sum / 3)`. Tanda kurungnya membuat pembagian `int` terjadi lebih
  dulu, lalu cast mengubah `7` menjadi `7.0`. Hasilnya juga `7.00`.
- `first + second + third / 3`. Tanpa tanda kurung hanya `third` yang dibagi,
  karena `/` dikerjakan sebelum `+`. Memakai variabel `sum`, atau tanda kurung
  di sekitar penjumlahannya, menghindari ini.

## Soal 3 — Jam, menit, detik

**Soal.** Pecah 7384 detik menjadi jam, menit, dan detik.

**Cara berpikir.** Satu jam adalah 3600 detik. `7384 / 3600` adalah berapa
jam utuh yang muat: `2`. `7384 % 3600` adalah sisanya setelah jam-jam itu:
`184` detik. Pecah sisa itu dengan cara yang sama memakai 60: `184 / 60`
adalah `3` menit, `184 % 60` adalah `4` detik. Periksa: 2 * 3600 + 3 * 60 + 4
adalah 7384.

**Solusi yang dikerjakan.**

```c
// Homework 12, problem 3 -- solution.
//
// 3600 seconds make an hour, 60 a minute. / gives how many whole
// hours fit; % gives what is left over, which is split again.

#include <stdio.h>

int main(void) {
    int total_seconds = 7384;

    printf("Total: %d\n", total_seconds);

    int hours = total_seconds / 3600;
    int rest = total_seconds % 3600;
    int minutes = rest / 60;
    int seconds = rest % 60;

    printf("%d s = %d h %d min %d s\n", total_seconds, hours, minutes, seconds);
    return 0;
}
```

Output:

    Total: 7384
    7384 s = 2 h 3 min 4 s

Dengan `total_seconds = 3661` program mencetak `3661 s = 1 h 1 min 1 s`, dan
dengan `59` mencetak `59 s = 0 h 0 min 59 s`.

**Kesalahan umum.**

- `minutes = total_seconds / 60;`. Itu menghitung semua menit, `123`,
  termasuk yang sudah dihitung sebagai jam. Bagi sisa setelah jam, atau pakai
  `total_seconds / 60 % 60`.
- Mengetik jawabannya, `printf("... 2 h 3 min 4 s\n")`. Cocok dengan baris
  yang diharapkan, tapi langsung salah begitu `total_seconds` berubah.

## Soal 4 — Lempar dua dadu

**Soal.** Lempar dua dadu dan cetak kedua hasil lemparan serta totalnya.

**Cara berpikir.** Tiga header: `<stdio.h>` untuk `printf`, `<stdlib.h>`
untuk `rand` dan `srand`, `<time.h>` untuk `time`. Beri seed sekali di awal
`main`. Setiap dadu adalah panggilan `rand() % 6 + 1` sendiri, disimpan di
variabelnya sendiri, supaya totalnya dihitung dari dua nilai yang sama dengan
yang dicetak.

**Solusi yang dikerjakan.**

```c
// Homework 12, problem 4 -- solution.
//
// srand runs once, at the start. Each die gets its own rand() call,
// so the two rolls are independent. rand() % 6 gives 0 to 5; + 1
// makes it 1 to 6.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));

    int die1 = rand() % 6 + 1;
    int die2 = rand() % 6 + 1;

    printf("Die 1: %d\n", die1);
    printf("Die 2: %d\n", die2);
    printf("Total: %d\n", die1 + die2);
    return 0;
}
```

Output (satu run):

    Die 1: 3
    Die 2: 1
    Total: 4

**Kesalahan umum.**

- `rand() % 6` tanpa `+ 1`. Hasil lemparannya `0` sampai `5`. Kelihatannya
  cukup acak sehingga bug ini mudah terlewat; munculnya `0` adalah tandanya.
- `int die1 = rand() % 6 + 1; int die2 = die1;`. Kedua dadu selalu
  menunjukkan angka yang sama. Setiap dadu butuh panggilan `rand()` sendiri.
- Mencetak `rand() % 6 + 1 + rand() % 6 + 1` sebagai total. Itu melempar dua
  dadu baru, jadi totalnya tidak cocok dengan dua lemparan yang dicetak di
  atasnya.
- Tidak memakai `srand`. Program mencetak lemparan yang sama di setiap run.

## Tantangan — Sisi miring

**Soal.** Hitung sisi miring segitiga siku-siku lalu cetak dengan dua desimal
dan dibulatkan ke bilangan bulat.

**Cara berpikir.** `a * a + b * b` adalah `25 + 49 = 74`, sebuah `int`.
`sqrt` menerima `double`, dan C mengonversi `int`-nya secara otomatis ketika
memanggil fungsi dari `<math.h>`. Hasilnya, `8.602...`, masuk ke variabel
`double` bernama `c`. Untuk nilai yang dibulatkan, `round(c)` memberi `9.0`,
sebuah `double`; cast `(int)` menjadikannya `int` `9`. Ingat `-lm` di perintah
compile:

    gcc -std=c17 -Wall -Wextra -pedantic -o hypotenuse exercises/12/homework/05-hypotenuse.c -lm

**Solusi yang dikerjakan.**

```c
// Homework 12, challenge -- solution.
//
// a * a + b * b is computed in int (74), then sqrt turns it into a
// double. round gives a double with nothing after the point (9.0),
// and the cast turns that into the int 9. Compile with -lm at the
// end, as in the starter.

#include <math.h>
#include <stdio.h>

int main(void) {
    int a = 5;
    int b = 7;

    printf("a = %d, b = %d\n", a, b);

    double c = sqrt(a * a + b * b);
    int c_rounded = (int)round(c);

    printf("c = %.2f\n", c);
    printf("c rounded = %d\n", c_rounded);
    return 0;
}
```

Output:

    a = 5, b = 7
    c = 8.60
    c rounded = 9

`pow(a, 2) + pow(b, 2)` juga bisa menggantikan `a * a + b * b`. Untuk kuadrat,
perkalian biasa lebih pendek dan hasilnya tepat.

**Kesalahan umum.**

- `(int)c` alih-alih `(int)round(c)`. Cast membuang desimalnya dan memberi
  `8`.
- Mencetak `round(c)` dengan `%d`. `round` mengembalikan `double`, dan GCC
  memberi warning `format '%d' expects argument of type 'int', but argument 2
  has type 'double'`.
- `a ^ 2 + b ^ 2`. `^` bukan operator pangkat. GCC memberi warning `suggest
  parentheses around arithmetic in operand of '^'`, yang tidak menunjuk
  masalah sebenarnya, dan hasilnya salah.
- Lupa `-lm`. Build-nya gagal dengan ``undefined reference to `sqrt'``, dan
  hal yang sama untuk `round`. Di sini `sqrt` bekerja pada variabel `a` dan
  `b`, jadi GCC tidak bisa menghitungnya saat meng-compile, dan programnya
  butuh library matematika.

## Selesai?

Sekarang kamu bisa menghitung dengan bilangan bulat dan desimal, mengonversi
di antara keduanya, memakai library matematika, dan melempar dadu. Bab
berikutnya, **Karakter dan string**, beralih ke teks: apa sebenarnya `char`
itu, dan bagaimana C menyimpan string di memori.
