# 13. Karakter dan string — Solusi PR

File solusi `.c` ada di `exercises/13/homework/solutions/`.

## Soal 1 — Tetangga

**Soal.** Cetak huruf sebelum dan sesudah `letter`, beserta kodenya.

**Cara berpikir.** `char` adalah angka, dan huruf-huruf di tabel tersusun
berurutan. Jadi `letter - 1` adalah kode huruf sebelumnya dan `letter + 1`
kode huruf sesudahnya. `%c` mencetak kode sebagai karakter, `%d` sebagai
angka. Nilai yang sama masuk ke kedua penanda di baris kedua.

**Solusi yang dikerjakan.**

```c
// Homework 13, problem 1 -- solution.
//
// A char is a number, so letter - 1 and letter + 1 are the codes of
// the letters before and after it. %c shows a code as a character,
// %d as a number.

#include <stdio.h>

int main(void) {
    char letter = 'G';

    printf("%c %c %c\n", letter - 1, letter, letter + 1);
    printf("%c is %d\n", letter, letter);
    return 0;
}
```

Output:

    F G H
    G is 71

Dengan `letter` berisi `'p'`, program mencetak `o p q` dan `p is 112`.

**Kesalahan umum.**

- Mengetik `'F'` dan `'H'` alih-alih menghitungnya. Output-nya benar untuk
  `'G'` dan salah untuk huruf lain.
- Mencetak `letter + 1` dengan `%d`. Yang tercetak `72`, kodenya, bukan
  hurufnya.
- Menulis `letter++` untuk mendapat huruf berikutnya. Itu mengubah
  `letter` sendiri, sehingga baris berikutnya mencetak `H is 72`.

## Soal 2 — Nilai sebuah digit

**Soal.** Cetak kode dan nilai sebuah karakter digit, lalu pakai nilainya
dalam perhitungan.

**Cara berpikir.** Kode `'7'` adalah 55, itulah yang dicetak `%d` untuk
`digit`. Nilai 7 adalah jarak `'7'` dari `'0'` di tabel, jadi
`digit - '0'`. Simpan di sebuah `int` sekali dan pakai di kedua baris.
Tanda kutip tunggal di sekitar `%c` pada baris pertama adalah teks biasa
di dalam format string.

**Solusi yang dikerjakan.**

```c
// Homework 13, problem 2 -- solution.
//
// The digit characters '0' to '9' have the codes 48 to 57, in order,
// so digit - '0' is the value of the digit.

#include <stdio.h>

int main(void) {
    char digit = '7';
    int value = digit - '0';

    printf("'%c' has code %d and value %d\n", digit, digit, value);
    printf("%d x 3 = %d\n", value, value * 3);
    return 0;
}
```

Output:

    '7' has code 55 and value 7
    7 x 3 = 21

**Kesalahan umum.**

- Menghitung `digit * 3`. Itu mengalikan kodenya: 55 kali 3 adalah 165.
- Mengurangi dengan `0` alih-alih `'0'`. `digit - 0` tetap 55; tanda
  kutipnya yang membuat beda.
- Mengurangi dengan `48`. Jawabannya benar, tapi `'0'` menjelaskan
  alasannya, dan pembaca tidak perlu hafal tabelnya untuk mengikutinya.

## Soal 3 — Huruf kapital

**Soal.** Ubah huruf pertama sebuah string menjadi huruf besar, lalu cetak
panjangnya dan ukuran array-nya.

**Cara berpikir.** Huruf pertama adalah `name[0]`. `toupper` memberi versi
huruf besarnya tapi tidak mengubah apa pun dengan sendirinya, jadi
hasilnya harus disimpan kembali ke `name[0]`. Setelah itu, `strlen`
menghitung 5 huruf dan `sizeof` memberi 20 dari deklarasinya.

**Solusi yang dikerjakan.**

```c
// Homework 13, problem 3 -- solution.
//
// name[0] is the first letter. toupper gives its upper-case version,
// which is stored back in the same position. strlen counts the text,
// sizeof the whole array.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20] = "keiko";

    name[0] = toupper(name[0]);
    printf("%s\n", name);
    printf("%zu letters in an array of %zu\n", strlen(name), sizeof(name));
    return 0;
}
```

Output:

    Keiko
    5 letters in an array of 20

**Kesalahan umum.**

- Memanggil `toupper(name[0]);` di barisnya sendiri. Fungsi itu
  mengembalikan huruf kapital, tidak ada yang menyimpannya, dan namanya
  tetap `keiko`.
- Memakai `name[1]` untuk huruf pertama. Posisi dimulai dari 0.
- Mencetak ukurannya dengan `%d`. GCC memberi warning bahwa argument-nya
  bertipe `size_t`, tipe untuk ukuran; `%zu` adalah penanda yang cocok.

## Soal 4 — Tempat untuk penanda akhir

**Soal.** Perbaiki dua array yang terlalu kecil untuk teksnya.

**Cara berpikir.** Hitung karakternya dan tambah satu untuk `'\0'`.
`"Jakarta"` berisi 7 huruf, jadi butuh 8. `"JKT"` berisi 3, jadi butuh 4.
Baca warning-nya: `8 chars into 4 available` dan `4 chars into 3
available` langsung memberi angkanya. Mengosongkan kurung siku,
`char city[] = "Jakarta";`, juga berhasil, karena compiler lalu menghitung
untukmu.

**Solusi yang dikerjakan.**

```c
// Homework 13, problem 4 -- solution.
//
// "Jakarta" is 7 characters plus the '\0', so it needs 8 chars;
// "JKT" needs 4.

#include <stdio.h>

int main(void) {
    char city[8] = "Jakarta";
    char code[4] = "JKT";

    printf("%s (%s)\n", city, code);
    return 0;
}
```

Output:

    Jakarta (JKT)

**Kesalahan umum.**

- Mengisi ukurannya dengan jumlah huruf, 7 dan 3. Warning kedua, yang
  tentang `NUL terminator`, tetap muncul, dan output-nya masih bisa berisi
  sampah setelah `JKT`.
- Menjalankan program sebelum memperbaikinya dan memercayai output-nya.
  Dengan warning itu, string-nya tidak punya `'\0'` dan `%s` membaca
  melewatinya; pada satu kali jalan barisnya keluar sebagai
  `Jaka (JKTJaka)`.

## Tantangan — Inisial

**Soal.** Kapitalkan dua nama dan bangun string dua huruf dari huruf
pertama keduanya.

**Cara berpikir.** Kerjakan dalam tiga langkah. Pertama, `toupper` pada
posisi 0 setiap nama, simpan kembali. Kedua, salin kedua huruf itu ke
`initials[0]` dan `initials[1]`. Ketiga, langkah yang mudah terlupa:
string butuh penanda akhirnya, jadi `initials[2]` diisi `'\0'`. Itulah
sebabnya `initials` punya 3 tempat untuk 2 huruf.

**Solusi yang dikerjakan.**

```c
// Homework 13, challenge -- solution.
//
// Each name's first letter is at position 0. After upper-casing,
// those two letters go into initials[0] and initials[1], and
// initials[2] gets the '\0' that ends the string.

#include <ctype.h>
#include <stdio.h>

int main(void) {
    char first[20] = "keiko";
    char last[20] = "tanaka";
    char initials[3];

    first[0] = toupper(first[0]);
    last[0] = toupper(last[0]);

    initials[0] = first[0];
    initials[1] = last[0];
    initials[2] = '\0';

    printf("%s %s (%s)\n", first, last, initials);
    return 0;
}
```

Output:

    Keiko Tanaka (KT)

**Kesalahan umum.**

- Melewatkan `initials[2] = '\0';`. Array-nya jadi tanpa penanda akhir,
  dan `%s` mencetak apa pun yang ada sesudahnya di memori.
- Menulis `initials = "KT";`. Array tidak bisa diberi nilai dengan `=`;
  ini error yang dibahas di bab ini.
- Mengisi `initials` sebelum mengkapitalkan nama. Inisialnya jadi `kt`.

## Selesai?

Sekarang kamu tahu dari apa string tersusun. Bab berikutnya, **Bekerja dengan
teks**, memakai `<string.h>` dan `snprintf` untuk menyalin, menggabungkan,
membandingkan, dan membangun string tanpa harus mengerjakannya satu
karakter demi satu karakter.
