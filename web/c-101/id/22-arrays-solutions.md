# 22. Array — Solusi PR

File solusi `.c` ada di `exercises/22/homework/solutions/`.

## Soal 1 — Langkah harian

**Soal.** Cetak langkah setiap hari, totalnya, dan rata-ratanya.

**Cara berpikir.** Satu loop atas array mengerjakan dua tugas: mencetak
`steps[i]` dan menambahkannya ke total. Jumlah elemennya berasal dari
`sizeof(steps) / sizeof(steps[0])`, jadi loop-nya tidak mengulang angka
7 dari deklarasi. Nomor hari mulai dari 1, indeks dari 0, jadi hari yang
dicetak adalah `i + 1`. Rata-ratanya butuh cast `(double)` dari Bab 20.

**Solusi yang dikerjakan.**

```c
// Homework 22, problem 1 -- solution.
//
// The count comes from sizeof, so the loop still fits if days are added
// to the list. The day number is the index plus 1.

#include <stdio.h>

int main(void) {
    int steps[7] = {4200, 8100, 6500, 10300, 3900, 12000, 7600};
    size_t count = sizeof(steps) / sizeof(steps[0]);
    int total = 0;

    for (size_t i = 0; i < count; i++) {
        printf("Day %zu: %d\n", i + 1, steps[i]);
        total += steps[i];
    }

    printf("Total: %d\n", total);
    printf("Average: %.1f\n", (double) total / count);
    return 0;
}
```

Output:

    Day 1: 4200
    Day 2: 8100
    Day 3: 6500
    Day 4: 10300
    Day 5: 3900
    Day 6: 12000
    Day 7: 7600
    Total: 52600
    Average: 7514.3

**Kesalahan umum.**

- Mencetak `i`, bukan `i + 1`. Minggunya jadi berjalan dari hari 0
  sampai hari 6.
- Tidak memakai cast: `total / count` membagi dua bilangan bulat. Karena
  `count` bertipe `size_t`, hasilnya juga `size_t`, dan mencetaknya
  dengan `%.1f` membuat GCC memberi warning bahwa `%f` mengharapkan
  `double`.
- Menulis `i <= count`. Putaran terakhir membaca `steps[7]`, melewati
  ujung array.

## Soal 2 — Urutan terbalik

**Soal.** Baca lima angka ke dalam array lalu cetak terbalik.

**Cara berpikir.** Mencetak terbalik hanya mungkin karena kelima angka
disimpan. Loop pertama mengisi `numbers[0]` sampai `numbers[4]`. Loop
kedua berjalan dari ujung ke awal. Penghitungnya `size_t`, yang tidak
bisa turun di bawah 0, jadi loop-nya memakai bentuk dari Bab 18: mulai
dari `count`, jalan selama `i > 0`, dan baca `numbers[i - 1]`.

**Solusi yang dikerjakan.**

```c
// Homework 22, problem 2 -- solution.
//
// The first loop fills the array from index 0 up. The second loop
// counts down with a size_t, so it stops before 0 and reads i - 1.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int numbers[5] = {0};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);
    char line[50] = "";

    for (size_t i = 0; i < count; i++) {
        printf("Number %zu: ", i + 1);
        fgets(line, sizeof line, stdin);
        numbers[i] = atoi(line);
    }

    printf("Reversed:");
    for (size_t i = count; i > 0; i--) {
        printf(" %d", numbers[i - 1]);
    }
    printf("\n");
    return 0;
}
```

    Number 1: 3
    Number 2: 8
    Number 3: 1
    Number 4: 9
    Number 5: 4
    Reversed: 4 9 1 8 3

Spasinya dicetak sebelum setiap angka, jadi barisnya tidak berakhir
dengan spasi.

**Kesalahan umum.**

- Menghitung mundur dengan `for (size_t i = count - 1; i >= 0; i--)`.
  GCC memberi warning bahwa `i >= 0` selalu benar untuk nilai unsigned,
  dan loop-nya membaca jauh di luar array saat `i` berputar balik
  (Bab 18).
- Mulai dari `i = count` dan membaca `numbers[i]`. Putaran pertama
  membaca `numbers[5]`, satu melewati ujung.
- Memakai satu variabel `int` untuk input, tanpa array. Saat tiba
  waktunya mencetak, hanya angka terakhir yang tersisa.

## Soal 3 — Menghitung yang di atas batas

**Soal.** Tulis `count_above` dan pakai untuk dua array yang panjangnya
berbeda.

**Cara berpikir.** Di dalam fungsi, ini pola menghitung dari Bab 20 atas
`values[0]` sampai `values[count - 1]`. Fungsi hanya membaca elemennya,
jadi parameternya `const int values[]`. Jumlah elemennya dihitung di
`main`, tempat `sizeof` masih melihat array-nya, lalu dikirim ke fungsi.

**Solusi yang dikerjakan.**

```c
// Homework 22, problem 3 -- solution.
//
// The function cannot find out how long the array is, so the caller
// passes the count. The same function then works for both arrays.

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

size_t count_above(const int values[], size_t count, int limit) {
    size_t above = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] > limit) {
            above++;
        }
    }
    return above;
}

int main(void) {
    int morning[6] = {12, 55, 70, 41, 50, 63};
    int evening[3] = {80, 20, 35};
    size_t morning_count = sizeof(morning) / sizeof(morning[0]);
    size_t evening_count = sizeof(evening) / sizeof(evening[0]);

    print_values(morning, morning_count);
    print_values(evening, evening_count);

    printf("Morning: %zu above 50\n", count_above(morning, morning_count, 50));
    printf("Evening: %zu above 50\n", count_above(evening, evening_count, 50));
    return 0;
}
```

    12, 55, 70, 41, 50, 63
    80, 20, 35
    Morning: 3 above 50
    Evening: 1 above 50

`50` di daftar pagi tidak di atas 50, jadi jumlahnya 3: 55, 70, dan 63.

**Kesalahan umum.**

- Memakai `sizeof(values) / sizeof(values[0])` di dalam fungsi. GCC
  memberi warning `-Wsizeof-array-argument`, dan hasilnya 2 untuk kedua
  array: ukuran pointer (8) dibagi ukuran `int` (4).
- Menguji `>=`, bukan `>`. Jumlah pagi menjadi 4.
- Mengirim jumlah yang salah, misalnya 6 untuk `evening`. Fungsinya lalu
  membaca tiga elemen melewati ujung `evening`. Compiler tidak bisa
  memeriksa apakah jumlahnya cocok dengan array-nya; menaruh jumlahnya
  tepat di samping baris `sizeof` membuatnya sulit salah.

## Soal 4 — Huruf kapital di awal kata

**Soal.** Ubah satu baris di tempat supaya setiap kata diawali huruf
besar dan sisanya huruf kecil.

**Cara berpikir.** Tes untuk awal kata sama dengan soal inisial di
Bab 20: `i == 0 || text[i - 1] == ' '`. Setiap karakter mendapat salah
satu dari dua perlakuan, jadi satu `if` / `else` memilih antara
`toupper` dan `tolower`. Fungsi ini mengubah array milik pemanggil, jadi
parameternya `char text[]`, tanpa `const`. Fungsi tidak butuh jumlah:
loop-nya berhenti di `'\0'`.

**Solusi yang dikerjakan.**

```c
// Homework 22, problem 4 -- solution.
//
// text is not const: the function changes the caller's characters.
// No count is passed, because the loop stops at the '\0'.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

void capitalise(char text[]) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (i == 0 || text[i - 1] == ' ') {
            text[i] = toupper(text[i]);
        } else {
            text[i] = tolower(text[i]);
        }
    }
}

int main(void) {
    char line[50] = "";

    printf("Name: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    capitalise(line);
    puts(line);
    return 0;
}
```

    Name: keIKo ana TANAKA
    Keiko Ana Tanaka

`toupper` dan `tolower` tidak mengubah karakter yang bukan huruf, jadi
spasi dan digit lewat begitu saja.

**Kesalahan umum.**

- Hanya membuat huruf pertama menjadi huruf besar, tanpa `else`. Sisa
  setiap kata tetap seperti aslinya: `KeIKo Ana TANAKA`.
- Mendeklarasikan parameternya sebagai `const char text[]`. Assignment
  ke `text[i]` lalu menghentikan compile dengan `assignment of read-only
  location`.
- Menyusun hasilnya di array lokal baru dan mencetaknya di dalam fungsi.
  Itu berhasil, tapi `line` milik pemanggil tidak berubah; tugasnya
  adalah mengubahnya.

## Tantangan — Jumlah tiap huruf

**Soal.** Hitung setiap huruf di satu baris, tanpa membedakan huruf
besar dan kecil, dan cetak huruf-huruf yang muncul.

**Cara berpikir.** Dua puluh enam penghitung terpisah berarti dua puluh
enam variabel. `int counts[26] = {0}` menampung semuanya, dan hurufnya
sendiri yang memilih penghitung: untuk huruf kecil `c`, indeksnya
`c - 'a'`. Itu berhasil karena kode `'a'` sampai `'z'` adalah 97 sampai
122, berurutan (Bab 13), jadi `'a' - 'a'` bernilai 0 dan `'z' - 'a'`
bernilai 25.

1. Buat loop atas baris itu. Untuk setiap huruf, ubah menjadi huruf
   kecil dan tambahkan 1 ke penghitungnya. Lewati semua yang bukan
   huruf.
2. Buat loop atas 26 penghitung. Untuk setiap penghitung di atas 0,
   hurufnya adalah `'a' + i`, hitungan yang sama dibalik.

**Solusi yang dikerjakan.**

```c
// Homework 22, challenge -- solution.
//
// counts[0] is for 'a', counts[1] for 'b', and so on: a lower-case
// letter c belongs at index c - 'a'. The letters a to z have codes that
// follow each other, so the index is 0 to 25.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int counts[26] = {0};

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            char c = tolower(line[i]);
            counts[c - 'a']++;
        }
    }

    for (int i = 0; i < 26; i++) {
        if (counts[i] > 0) {
            printf("%c: %d\n", 'a' + i, counts[i]);
        }
    }
    return 0;
}
```

    Text: Keiko Tanaka
    a: 3
    e: 1
    i: 1
    k: 3
    n: 1
    o: 1
    t: 1

`K` di `Keiko` dan huruf-huruf `k` di dalamnya dihitung bersama, karena
setiap huruf lewat `tolower` lebih dulu. Loop kedua memakai penghitung
`int`, jadi `'a' + i` bertipe `int` dan bisa dicetak dengan `%c`.

**Kesalahan umum.**

- Tidak memakai `tolower`. Untuk `'K'`, `c - 'a'` adalah 75 - 97 = -22,
  indeks sebelum awal array. GCC tidak memberi warning, dan program
  menulis ke memori yang bukan miliknya.
- Tidak memakai tes `isalpha`. Spasi memberi `' ' - 'a'`, yaitu -65,
  masalah yang sama.
- Mendeklarasikan `int counts[26];` tanpa `= {0}`. Penghitungnya mulai
  dengan sampah, dan output-nya menampilkan angka acak yang besar.

## Selesai?

Sekarang kamu bisa menyimpan banyak nilai bertipe sama di dalam array,
membuat loop atasnya, menyalinnya, dan mengirimnya ke fungsi bersama
jumlah elemennya. Bab berikutnya, **Bekerja dengan array**, memakai itu
untuk mencari, mengurutkan, menyisipkan, dan menghapus, lalu menambahkan
array dua dimensi dan array berisi string.
