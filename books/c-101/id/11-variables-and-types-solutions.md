# 11. Variabel dan tipe — Solusi PR

File solusi `.c` ada di `exercises/11/homework/solutions/`.

## Soal 1 — Sebelum dan sesudah

**Soal.** Deklarasikan dua variabel, cetak, ubah, lalu cetak lagi.

**Cara berpikir.** Deklarasi datang lebih dulu, dengan tipe `int` dan nilai
awal. Baris cetaknya butuh dua `%d`, satu untuk setiap variabel, dengan urutan
yang sama seperti nilai-nilai setelah format string. Untuk perubahannya,
variabelnya sudah ada, jadi barisnya berupa assignment biasa tanpa `int` di
depannya. `printf` kedua adalah salinan persis dari yang pertama: panggilan
yang sama mencetak output yang berbeda karena nilai di dalam variabelnya sudah
berubah.

**Solusi yang dikerjakan.**

```c
// Homework 11, problem 1 -- solution.
//
// The variables are declared once, with a type. The second time only
// = is used, which replaces the old values.

#include <stdio.h>

int main(void) {
    int gold = 100;
    int level = 1;

    printf("Gold: %d, level: %d\n", gold, level);

    gold = 250;
    level = 2;
    printf("Gold: %d, level: %d\n", gold, level);
    return 0;
}
```

Output:

    Gold: 100, level: 1
    Gold: 250, level: 2

**Kesalahan umum.**

- Menulis `int gold = 250;` untuk perubahannya. Itu mendeklarasikan `gold`
  untuk kedua kalinya, dan GCC berhenti dengan `redefinition of 'gold'`.
- Mencetak dengan angka yang diketik langsung, `printf("Gold: 250, ...")`.
  Output-nya terlihat benar, tapi program tidak lagi menunjukkan nilai
  variabelnya.

## Soal 2 — Pilih tipenya

**Soal.** Pilih tipe untuk masing-masing dari lima nilai lalu cetak.

**Cara berpikir.** Tanyakan apa setiap nilai itu:

- `32` siswa: hitungan, bilangan bulat, jadi `int`.
- `1.65` meter: punya titik desimal, jadi `double`.
- huruf C: satu karakter, jadi `char`, ditulis `'C'` dengan tanda kutip
  tunggal.
- `true`: nilai ya/tidak, jadi `bool`, yang butuh `#include <stdbool.h>`.
- `40` kursi yang tidak pernah berubah: `int` dengan `const` di depannya.
  Nama `SEATS` sudah ditulis dengan huruf besar, seperti konstanta.

Lalu pilih penanda yang cocok dengan setiap tipe: `%d`, `%.2f`, `%c`, `%d`
untuk `bool`, dan `%d`.

**Solusi yang dikerjakan.**

```c
// Homework 11, problem 2 -- solution.
//
// Whole numbers are int, a decimal is double, one letter is char,
// true/false is bool (from stdbool.h). SEATS never changes, so it is
// const and written in capitals.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int students = 32;
    double height = 1.65;
    char row = 'C';
    bool locked = true;
    const int SEATS = 40;

    printf("Students: %d\n", students);
    printf("Height: %.2f\n", height);
    printf("Row: %c\n", row);
    printf("Locked: %d\n", locked);
    printf("Seats: %d\n", SEATS);
    return 0;
}
```

Output:

    Students: 32
    Height: 1.65
    Row: C
    Locked: 1
    Seats: 40

**Kesalahan umum.**

- `int height = 1.65;`. Bisa di-compile tanpa warning, dan `height` berisi
  `1`. Lalu `%.2f` dengan `int` mendapat warning format.
- `char row = "C";` dengan tanda kutip ganda. `"C"` adalah string, bukan
  karakter, dan GCC melaporkan `initialization of 'char' from 'char *'`.
- Mencetak `height` dengan `%f`. Bisa, tapi tercetak `1.650000`.
- Lupa `#include <stdbool.h>`. GCC berhenti dengan `unknown type name 'bool'`
  dan menyarankan baris yang hilang.

## Soal 3 — Perbaiki error-nya

**Soal.** Buat file yang rusak bisa di-compile dan mencetak output yang
diharapkan.

**Cara berpikir.** Compile, lalu baca pesan pertama. GCC melaporkan empat
error dan satu warning:

    exercises/11/homework/03-fix-the-errors.c: In function 'main':
    exercises/11/homework/03-fix-the-errors.c:16:5: error: unknown type name 'bool'
       16 |     bool alive = true;
          |     ^~~~
    exercises/11/homework/03-fix-the-errors.c:12:1: note: 'bool' is defined in header '<stdbool.h>'; this is probably fixable by adding '#include <stdbool.h>'
       11 | #include <stdio.h>
      +++ |+#include <stdbool.h>
       12 | 
    exercises/11/homework/03-fix-the-errors.c:16:18: error: 'true' undeclared (first use in this function)
       16 |     bool alive = true;
          |                  ^~~~
    exercises/11/homework/03-fix-the-errors.c:16:18: note: 'true' is defined in header '<stdbool.h>'; this is probably fixable by adding '#include <stdbool.h>'
    exercises/11/homework/03-fix-the-errors.c:16:18: note: each undeclared identifier is reported only once for each function it appears in
    exercises/11/homework/03-fix-the-errors.c:18:12: error: assignment of read-only variable 'MAX_HP'
       18 |     MAX_HP = 120;
          |            ^
    exercises/11/homework/03-fix-the-errors.c:19:30: error: 'HP' undeclared (first use in this function); did you mean 'hp'?
       19 |     printf("HP: %d of %d\n", HP, MAX_HP);
          |                              ^~
          |                              hp
    exercises/11/homework/03-fix-the-errors.c:15:9: warning: unused variable 'hp' [-Wunused-variable]
       15 |     int hp = 80;
          |         ^~

Kerjakan satu per satu:

1. **`unknown type name 'bool'`** dan **`'true' undeclared`** punya satu
   penyebab, dan note-nya memberi perbaikannya: tambahkan
   `#include <stdbool.h>`.
2. **`assignment of read-only variable 'MAX_HP'`**: `MAX_HP` adalah `const`.
   Soalnya bilang maksimumnya tetap 100, jadi assignment itulah bug-nya.
   Hapus barisnya.
3. **`'HP' undeclared ... did you mean 'hp'?`**: nama membedakan huruf besar
   dan kecil. Variabelnya `hp`.
4. **`unused variable 'hp'`** hilang dengan perbaikan 3, karena `hp` sekarang
   dibaca.

**Solusi yang dikerjakan.**

```c
// Homework 11, problem 3 -- solution.
//
// Fixes: added #include <stdbool.h> for bool, removed the assignment
// to the constant MAX_HP, and corrected HP to hp (names are case
// sensitive).

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    const int MAX_HP = 100;
    int hp = 80;
    bool alive = true;

    printf("HP: %d of %d\n", hp, MAX_HP);
    printf("Alive: %d\n", alive);
    return 0;
}
```

Output:

    HP: 80 of 100
    Alive: 1

**Kesalahan umum.**

- Menghapus `const` supaya error read-only-nya diam. Programnya lalu bisa
  di-compile tapi mencetak `HP: 80 of 120`, yang bukan output yang
  diharapkan. Error itu menunjuk kesalahan yang nyata; `const` sudah
  menjalankan tugasnya.
- Mengganti nama variabelnya menjadi `HP` alih-alih memperbaiki panggilannya.
  Bisa di-compile, tapi `HP` dengan huruf besar terbaca sebagai konstanta,
  padahal `hp` berubah selama permainan.

## Tantangan — Tukar dua variabel

**Soal.** Tukar nilai `left` dan `right`.

**Cara berpikir.** Cara yang paling jelas tidak berhasil:

```c
left = right;    // left is 8, the 3 is gone
right = left;    // right gets 8 too
```

Assignment pertama menimpa `3`, dan tidak ada yang mengingatnya. Dua gelas
berisi minuman berbeda tidak bisa ditukar isinya tanpa gelas ketiga. Simpan
nilai `left` di variabel ketiga dulu, lalu timpa `left`, lalu salin nilai yang
disimpan ke `right`. Telusuri dengan tangan seperti di Bab 04:

| Langkah | `left` | `right` | `temp` |
|---|---|---|---|
| awal | 3 | 8 | |
| `int temp = left;` | 3 | 8 | 3 |
| `left = right;` | 8 | 8 | 3 |
| `right = temp;` | 8 | 3 | 3 |

**Solusi yang dikerjakan.**

```c
// Homework 11, challenge -- solution.
//
// left = right alone would lose the 3. So the 3 is saved in a third
// variable first, then copied into right at the end.

#include <stdio.h>

int main(void) {
    int left = 3;
    int right = 8;

    printf("Before: left = %d, right = %d\n", left, right);

    int temp = left;
    left = right;
    right = temp;

    printf("After:  left = %d, right = %d\n", left, right);
    return 0;
}
```

Output:

    Before: left = 3, right = 8
    After:  left = 8, right = 3

Variabel boleh dideklarasikan di tengah `main`, seperti `temp` di sini,
asalkan berada sebelum baris yang memakainya.

**Kesalahan umum.**

- Versi dua baris di atas, yang mencetak `left = 8, right = 8`.
- Urutan tiga barisnya salah. Setiap baris harus menyalin nilai yang belum
  ditimpa. Tabel penelusuran seperti di atas langsung menunjukkan masalahnya.

## Selesai?

Sekarang kamu bisa menyimpan nilai, mengubahnya, dan memilih tipe untuk
masing-masing. Bab berikutnya, **Angka dan matematika**, menghitung dengan
nilai-nilai itu: aritmetika, pembagian dengan bilangan bulat dan desimal,
fungsi-fungsi `math.h`, dan angka acak.
