# 09. Perintah cetak — Solusi PR

File solusi `.c` ada di `exercises/09/homework/solutions/`.

## Soal 1 — Baris yang rapi

**Soal.** Bangun satu kalimat yang tepat dengan satu panggilan `printf`.

**Cara berpikir.** Tulis kalimatnya seperti yang kamu inginkan muncul, lalu
ganti setiap nilai dengan penandanya: `Keiko` dengan `%s`, `95` dan `7`
dengan `%d`. Sisanya, spasi dan kata, tetap di dalam format string. Lalu
tuliskan nilai-nilainya setelah format string dengan urutan yang sama seperti
penandanya.

**Solusi yang dikerjakan.**

```c
// Homework 09, problem 1 -- solution.
//
// Each value replaces its placeholder in order: Keiko goes into %s,
// 95 and 7 into the two %d.

#include <stdio.h>

int main(void) {
    printf("%s has %d HP at level %d\n", "Keiko", 95, 7);
    return 0;
}
```

Output:

    Keiko has 95 HP at level 7

**Kesalahan umum.**

- Urutan nilai yang salah. `printf` mengisi penanda dari kiri ke kanan, jadi
  `"Keiko", 7, 95` mencetak `Keiko has 7 HP at level 95`.
- Lupa `\n`. Barisnya tercetak, tapi prompt terminal yang muncul setelahnya
  menempel di ujung baris itu.
- Memberi tanda kutip pada angka. `"95"` adalah string, dan `%d` butuh angka.
  GCC memberi warning, dan program mencetak angka yang tidak bermakna.

## Soal 2 — Label harga

**Soal.** Cetak `Coffee: 3.50 (10% off)` dengan satu panggilan `printf`.

**Cara berpikir.** Tiga nilai, tiga penanda: `%s` untuk nama, `%.2f` untuk
harga dengan dua digit, `%d` untuk diskon. Tanda persen setelah diskon adalah
teks biasa, jadi ditulis `%%`.

**Solusi yang dikerjakan.**

```c
// Homework 09, problem 2 -- solution.
//
// %.2f prints two digits after the point; %% prints the percent sign.

#include <stdio.h>

int main(void) {
    printf("%s: %.2f (%d%% off)\n", "Coffee", 3.5, 10);
    return 0;
}
```

Output:

    Coffee: 3.50 (10% off)

**Kesalahan umum.**

- Memakai `%f` alih-alih `%.2f`, yang mencetak `3.500000`.
- Menulis satu `%` saja sebelum ` off`. `printf` membaca `% o` sebagai
  penanda dan GCC memberi warning: `format '%o' expects a matching 'unsigned
  int' argument`.
- Memakai `%d` untuk `3.5`. `%d` hanya untuk bilangan bulat. GCC memberi
  warning bahwa argument-nya bertipe `double`.

## Soal 3 — Tanda kutip dan backslash

**Soal.** Cetak baris yang berisi tanda kutip ganda dan backslash.

**Cara berpikir.** Telusuri barisnya karakter demi karakter. Setiap `"` yang
merupakan bagian dari teks menjadi `\"`, dan setiap `\` menjadi `\\`. Tanda
kutip yang membuka dan menutup string tetap seperti apa adanya. `puts`
menambahkan baris baru, jadi `\n` tidak diperlukan.

**Solusi yang dikerjakan.**

```c
// Homework 09, problem 3 -- solution.
//
// Each " that is part of the text is written \", and each backslash
// is written \\.

#include <stdio.h>

int main(void) {
    puts("Keiko said \"Windows reaches Ubuntu at \\\\wsl.localhost\\Ubuntu\"");
    puts("Done.");
    return 0;
}
```

Output:

    Keiko said "Windows reaches Ubuntu at \\wsl.localhost\Ubuntu"
    Done.

**Kesalahan umum.**

- Menulis path-nya dengan backslash tunggal. `\w` dan `\U` bukan escape
  sequence yang valid; GCC melaporkan `unknown escape sequence: '\w'` untuk
  yang pertama dan sebuah error untuk `\U`, yang memulai jenis escape yang
  lain.
- Menulis `\\` untuk dua backslash di awal. Hasilnya hanya satu. Masing-masing
  butuh `\\` sendiri, jadi string-nya berisi empat.
- Lupa memberi escape pada `"` terakhir sebelum tanda kutip penutup. String-nya
  lalu berakhir terlalu cepat dan barisnya tidak bisa di-compile.

## Soal 4 — Tabel stat

**Soal.** Cetak baris judul dan tiga baris dengan kolom yang rapi.

**Cara berpikir.** Tulis satu format string untuk baris data: `%-8s` untuk
nama yang rata kiri, lalu dua `%7d` untuk angka, satu spasi di antara kolom.
Baris judul memakai lebar yang sama, dengan `%7s` di tempat `%7d` karena isi
judul adalah string. `Defense` panjangnya 7 karakter, itulah sebabnya lebarnya
7.

**Solusi yang dikerjakan.**

```c
// Homework 09, problem 4 -- solution.
//
// One format string for every row. The header uses %7s where the
// data rows use %7d, because the header cells are strings.

#include <stdio.h>

int main(void) {
    printf("%-8s %7s %7s\n", "Name", "Attack", "Defense");
    printf("%-8s %7d %7d\n", "Keiko", 12, 8);
    printf("%-8s %7d %7d\n", "Bo", 7, 15);
    printf("%-8s %7d %7d\n", "Amara", 20, 3);
    return 0;
}
```

Output:

    Name      Attack Defense
    Keiko         12       8
    Bo             7      15
    Amara         20       3

**Kesalahan umum.**

- Membuat angka rata kiri dengan `%-7d`. Hasilnya jalan, tapi digit satuannya
  tidak lagi sejajar, sehingga kolom angka lebih sulit dibaca.
- Memakai `%-8s` untuk judul dan lebar yang berbeda untuk baris data. Judulnya
  lalu bergeser dari kolomnya. Salin lebarnya dengan persis.
- Memisahkan kolom dengan `\t`. Terlihat benar sampai ada nama yang panjangnya
  8 karakter atau lebih.

## Tantangan — Kwitansi

**Soal.** Cetak kwitansi kecil: baris item, satu baris tanda hubung, lalu total.

**Cara berpikir.** Setiap baris, termasuk total, punya bentuk yang sama: nama
rata kiri dan harga rata kanan. Jadi keempatnya memakai format string yang
sama, `"%-10s %6.2f\n"`. Sepuluh karakter untuk nama ditambah satu spasi
ditambah enam untuk harga membuat setiap baris 17 karakter, jadi baris tanda
hubungnya berisi 17 tanda hubung. Totalnya adalah sebuah ekspresi, `3.50 +
2.25 + 4.00`, yang dijumlahkan C sebelum `printf` mencetaknya.

**Solusi yang dikerjakan.**

```c
// Homework 09, challenge -- solution.
//
// Every line uses the same format, so the prices line up. The total
// is computed from the three prices, not typed in.

#include <stdio.h>

int main(void) {
    printf("%-10s %6.2f\n", "apple", 3.50);
    printf("%-10s %6.2f\n", "bread", 2.25);
    printf("%-10s %6.2f\n", "milk", 4.00);
    puts("-----------------");
    printf("%-10s %6.2f\n", "Total", 3.50 + 2.25 + 4.00);
    return 0;
}
```

Output:

    apple        3.50
    bread        2.25
    milk         4.00
    -----------------
    Total        9.75

**Kesalahan umum.**

- Mengetik total sebagai `9.75` alih-alih menghitungnya. Total yang dihitung
  menunjukkan apa yang dijumlahkan, dan tetap benar ketika kamu mengubah
  harga; total yang diketik tidak.
- Menulis harga sebagai `3.50` tapi memakai `%d`. GCC memberi warning bahwa
  argument-nya bertipe `double`.

## Selesai?

Sekarang kamu bisa mencetak nilai persis seperti yang kamu inginkan. Bab
terakhir bagian ini, **Membaca error dan warning compiler**, membahas teks yang
dicetak GCC ketika ada yang salah, termasuk warning yang disebut di halaman
ini.
