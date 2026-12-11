# 15. Mendapatkan input — Solusi PR

File solusi `.c` ada di `exercises/15/homework/solutions/`.

## Soal 1 — Sapa dengan nama

**Soal.** Tampilkan prompt, baca nama lengkap, sapa dengan tanda seru.

**Cara berpikir.** Nama bisa berisi spasi, jadi `scanf("%s")` tidak bisa
dipakai: ia berhenti di spasi. `fgets` membaca seluruh baris. `fgets`
menyimpan baris barunya, jadi hapus dulu sebelum mencetak, atau `!` akan
jatuh ke baris berikutnya. Deklarasikan array yang cukup besar untuk nama
apa pun yang kamu perkirakan.

**Solusi yang dikerjakan.**

```c
// Homework 15, problem 1 -- solution.
//
// fgets reads the whole line, spaces included, and keeps the newline
// at the end. strcspn finds where the newline is, and writing '\0'
// there ends the string one character earlier.

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Hello, %s!\n", name);
    return 0;
}
```

Dengan mengetik `Keiko Tanaka`, output-nya:

    Full name: Keiko Tanaka
    Hello, Keiko Tanaka!

**Kesalahan umum.**

- Melewatkan baris `strcspn`. Baris barunya tetap ada di `name`, dan
  output-nya `Hello, Keiko Tanaka` dengan `!` sendirian di baris bawahnya.
- Menulis `fgets(&name, ...)`. Array `char` tidak memakai `&`. GCC
  berhenti dengan `passing argument 1 of 'fgets' from incompatible
  pointer type`.
- Menulis `"\n"` sebagai `'\n'` di `strcspn`. Argument keduanya adalah
  string, dengan tanda kutip ganda. GCC berhenti dengan `passing argument
  2 of 'strcspn' makes pointer from integer without a cast`.
- Lupa `#include <string.h>`. GCC berhenti dengan `implicit declaration
  of function 'strcspn'`.

## Soal 2 — Jumlah dua angka

**Soal.** Baca dua angka di baris terpisah; cetak `a + b = c`.

**Cara berpikir.** Dua prompt, dua panggilan `fgets`, dua panggilan
`atoi`. Satu array `line` cukup asalkan setiap jawaban dikonversi sebelum
`fgets` berikutnya menimpanya. `atoi` berhenti di baris baru, jadi langkah
`strcspn` tidak diperlukan untuk angka.

**Solusi yang dikerjakan.**

```c
// Homework 15, problem 2 -- solution.
//
// One line buffer is enough: each number is converted with atoi
// before the next fgets overwrites the buffer. atoi stops at the
// newline, so it does not need to be removed first.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("First number:  ");
    fgets(line, sizeof line, stdin);
    int a = atoi(line);

    printf("Second number: ");
    fgets(line, sizeof line, stdin);
    int b = atoi(line);

    printf("%d + %d = %d\n", a, b, a + b);
    return 0;
}
```

Dengan mengetik `3` dan `4`, output-nya:

    First number:  3
    Second number: 4
    3 + 4 = 7

**Kesalahan umum.**

- Membaca kedua baris dulu lalu mengonversinya belakangan, dengan satu
  array. `fgets` kedua menimpa jawaban pertama, jadi kedua angka menjadi
  angka kedua: `4 + 4 = 8`.
- Mencetak `line` dengan `%d`. `line` adalah teks; `%d` butuh `int` yang
  diberikan `atoi`. GCC memberi warning tentang tipenya.
- Lupa `#include <stdlib.h>`. GCC berhenti dengan `implicit declaration
  of function 'atoi'`.
- Mengetik `3.7`. `atoi` berhenti di titik dan memberikan `3`, tanpa
  pesan.

## Soal 3 — Pertanyaan yang terlewat

**Soal.** Pertanyaan nama tidak pernah menunggu. Perbaiki cara level
dibaca.

**Cara berpikir.** Ikuti antreannya. Pengguna mengetik `7` lalu Enter,
jadi antreannya berisi `7\n`. `scanf("%d")` mengambil `7` dan menyisakan
`\n`. `fgets` untuk nama langsung menemukan `\n` itu dan selesai dengan
baris kosong, jadi output-nya dimulai dengan nama kosong:

    Level: 7
    Name:   is level 7.

Perbaikannya adalah pola dari bab ini: baca level dengan `fgets` juga, ke
array terpisah, lalu konversi dengan `atoi`. `fgets` mengambil seluruh
baris termasuk `\n`, jadi antreannya kosong saat pertanyaan nama datang.

**Solusi yang dikerjakan.**

```c
// Homework 15, problem 3 -- solution.
//
// scanf("%d") stopped before the newline, and fgets read that newline
// as an empty answer. Reading the level with fgets as well takes the
// whole line, newline included, so the name question waits.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int level = 0;
    char name[50] = "";
    char line[50] = "";

    printf("Level: ");
    fgets(line, sizeof line, stdin);
    level = atoi(line);

    printf("Name:  ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("%s is level %d.\n", name, level);
    return 0;
}
```

Dengan mengetik `7` dan `Keiko Tanaka`, output-nya:

    Level: 7
    Name:  Keiko Tanaka
    Keiko Tanaka is level 7.

**Kesalahan umum.**

- Membaca level ke `name` lalu mengonversinya dari sana. Ini berjalan,
  tapi hanya karena nama dibaca setelah konversi. Array `line` terpisah
  menjaga kedua tugas itu tetap terpisah.
- Mengganti pembacaan nama menjadi `scanf("%49s", name)`. Pertanyaannya
  memang menunggu, tapi `Keiko Tanaka` menjadi `Keiko`.

## Soal 4 — Persegi panjang

**Soal.** Baca lebar dan tinggi dari satu baris; cetak luas dan keliling.

**Cara berpikir.** Satu baris, dua nilai: `fgets` membaca barisnya, lalu
`sscanf` mengambil dua `%d` darinya. Setiap variabel diberi `&`, sama
seperti `scanf`. Keliling adalah keempat sisi: `2 * (width + height)`.
Tanda kurung membuat penjumlahan dikerjakan lebih dulu.

**Solusi yang dikerjakan.**

```c
// Homework 15, problem 4 -- solution.
//
// sscanf works like scanf, but reads from a string instead of the
// keyboard. "%d %d" takes two whole numbers separated by spaces.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    printf("Area: %d\n", width * height);
    printf("Perimeter: %d\n", 2 * (width + height));
    return 0;
}
```

Dengan mengetik `4 5`, output-nya:

    Width and height: 4 5
    Area: 20
    Perimeter: 18

**Kesalahan umum.**

- Lupa `&` sebelum `width` atau `height`. GCC memberi warning `format '%d'
  expects argument of type 'int *'`, seperti di bab tadi.
- Mengetik `4,5`. Format string-nya punya spasi di antara kedua `%d`,
  bukan koma, jadi `sscanf` berhenti di koma. `width` bernilai `4`,
  `height` tetap `0`, dan program mencetak `Area: 0` dan `Perimeter: 8`.
- Menulis `2 * width + height`. Perkalian dikerjakan lebih dulu, jadi
  hasilnya `8 + 5 = 13`.

## Tantangan — BMI

**Soal.** Baca nama, tinggi, dan berat; cetak BMI dengan satu angka di
belakang titik.

**Cara berpikir.** Tiga jawaban, masing-masing di barisnya sendiri. Nama
adalah teks, jadi butuh langkah `strcspn`. Tinggi dan berat punya titik
desimal, jadi dikonversi dengan `atof` ke variabel `double`. `%.1f`
mencetak satu digit di belakang titik. Prompt-nya diberi spasi tambahan
supaya jawabannya sejajar.

**Solusi yang dikerjakan.**

```c
// Homework 15, challenge -- solution.
//
// The name is read as text and cleaned with strcspn. Height and weight
// are decimals, so they are converted with atof into doubles.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char line[50] = "";

    printf("Name:             ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Height in metres: ");
    fgets(line, sizeof line, stdin);
    double height = atof(line);

    printf("Weight in kg:     ");
    fgets(line, sizeof line, stdin);
    double weight = atof(line);

    double bmi = weight / (height * height);
    printf("%s, your BMI is %.1f\n", name, bmi);
    return 0;
}
```

Dengan mengetik `Keiko Tanaka`, `1.78`, dan `72.5`, output-nya:

    Name:             Keiko Tanaka
    Height in metres: 1.78
    Weight in kg:     72.5
    Keiko Tanaka, your BMI is 22.9

**Kesalahan umum.**

- Memakai `atoi` untuk tinggi. `1.78` menjadi `1`, dan BMI-nya keluar
  sebagai `72.5`.
- Mengetik huruf untuk tinggi. `atof` memberikan `0.0`, pembagiannya
  dengan nol, dan BMI tercetak sebagai `inf` ("infinity"). Membagi
  `double` dengan nol tidak menghentikan program; membagi `int` dengan
  nol menghentikannya (Bab 12).
- Memasukkan tinggi dalam sentimeter (`178`). BMI tercetak sebagai `0.0`.
- Lupa tanda kurung: `weight / height * height` membagi dengan tinggi lalu
  mengalikannya lagi dengan tinggi, sehingga hasilnya kembali ke berat.

## Selesai?

Semua bab Bagian 3 sudah selesai. Mini-proyeknya,
[Lembar Karakter](project-02-character-sheet.html), memakai semua yang ada
di Bab 11 sampai 15.
