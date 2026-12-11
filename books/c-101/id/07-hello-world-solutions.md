# 07. Halo, Dunia — Solusi PR

Coba setiap soal sendiri dulu. PR ini tentang proses belajarnya, bukan sekadar
jawabannya. Kalau sebuah soal tidak kunjung berhasil, baca bagian
**Cara berpikir** dan coba lagi *sebelum* melihat solusi yang sudah
dikerjakan.

File solusi `.c` ada di `exercises/07/homework/solutions/`.
Penjelasan di bawah menjelaskan *mengapa* setiap solusi terlihat seperti itu.

## Soal 1 — Sapa dirimu sendiri

**Soal.** Cetak sebuah sapaan, nama depanmu, dan game favoritmu dalam tiga
baris terpisah.

**Cara berpikir.** `printf` mencetak persis apa yang ada di string-nya, dan
baris baru hanya dimulai di tempat string berisi `\n`. Tiga baris berarti tiga
string yang masing-masing diakhiri `\n`. Tiga panggilan `printf` adalah cara
paling jelas untuk menulisnya; urutan panggilan adalah urutan baris di layar.

**Solusi yang dikerjakan.**

```c
// Homework 07, problem 1 -- solution.
//
// Pick any greeting, name, and game. The point is that there are
// three printf calls, each ending in \n, producing three lines.

#include <stdio.h>

int main(void) {
    printf("Hello there!\n");
    printf("Keiko\n");
    printf("Minecraft\n");
    return 0;
}
```

Saat dijalankan, terminal mencetak:

    Hello there!
    Keiko
    Minecraft

Tiga panggilan `puts` tanpa `\n` menghasilkan output yang sama.

**Kesalahan umum.**

- Lupa `\n`. Semuanya lalu masuk ke **satu** baris,
  `Hello there!KeikoMinecraft`, dengan prompt PowerShell menempel di ujungnya.
- Menulis `/n` alih-alih `\n`. Garis miringnya terbalik, jadi itu bukan escape
  sequence; `/n` dicetak sebagai dua karakter `/` dan `n`.
- Lupa tanda kutip. `printf(Hello there!\n);` tidak bisa di-compile: tanpa tanda
  kutip, C membaca `Hello` dan `there` sebagai nama, bukan teks.

## Soal 2 — Cetak sebuah quote

**Soal.** Cetak quote di baris pertama dan pengarang di baris kedua.

**Cara berpikir.** Dua panggilan `printf`. Yang pertama mencetak quote
(dengan tanda kutip gandanya sebagai bagian dari teks); yang kedua mencetak
pengarang dengan tanda strip di depan.

Satu hal yang perlu diperhatikan: quote-nya sendiri mengandung tanda kutip
ganda (`"`). C mengakhiri string di `"` berikutnya yang ditemukan, jadi `"`
biasa di dalam string akan mengakhirinya terlalu cepat. Tulis `\"` untuk setiap
tanda kutip ganda yang menjadi bagian dari teks. Backslash memberi tahu C bahwa
tanda kutip ini adalah karakter yang dicetak, bukan akhir string.

**Solusi yang dikerjakan.**

```c
// Homework 07, problem 2 -- solution.
//
// The trick: write \" for each double quote that is part of the text,
// so the compiler does not take it as the end of the string.

#include <stdio.h>

int main(void) {
    printf("\"The best way to predict the future is to invent it.\"\n");
    printf("                                            - Alan Kay\n");
    return 0;
}
```

Output:

    "The best way to predict the future is to invent it."
                                                - Alan Kay

Spasi di depan pada string kedua mendorong pengarang ke dekat sisi kanan quote.

**Kesalahan umum.**

- Menulis `printf(""The best way...."\n");`. `""` pertama adalah string kosong,
  lalu C menemukan kata `The` dan berhenti dengan error seperti
  `expected ')' before 'The'`.
- Membungkus string dengan tanda kutip tunggal. Itu berhasil di beberapa bahasa,
  tapi tidak di C.
- Menggunakan **smart quotes** (`“ ”`) bukan tanda kutip lurus (`"`). Program
  pengolah kata memasukkan ini; editor kode tidak. VS Code aman, tapi periksa
  ulang teks yang disalin dari website. GCC melaporkannya sebagai
  `stray '\342' in program`.

## Soal 3 — Perbaiki error-nya

**Soal.** File starter punya lebih dari satu kesalahan. Buat file itu bisa
di-compile dan mencetak `All good now.`

**Cara berpikir.** Compile file-nya. Baca error pertama. Perbaiki tepat apa
yang disebutkan. Compile lagi, baca error berikutnya, dan ulangi sampai file
bisa di-compile tanpa error atau warning. Lalu jalankan.

Jangan coba menemukan semua kesalahan dengan mata dulu. Error adalah petunjuk
gratis.

**Solusi yang dikerjakan.** File starter terlihat seperti ini:

```c
// Homework 07, problem 3: Fix the error.
//
// This file does not compile. There is more than one mistake.
// Fix everything until the last line printed is exactly:
//
//   All good now.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix exercises/07/homework/03-fix-the-error.c
// Run:     .\fix.exe

#include <studio.h>

int main(void) {
    Printf("Halfway there\n")
    printf("All good now.\n);
    return 0;
}
```

Ada empat masalah. GCC melaporkannya dalam dua putaran:

1. Compile pertama langsung berhenti dengan
   `fatal error: studio.h: No such file or directory` di baris 11. Nama
   file-nya `stdio.h` (*standard input/output*), bukan `studio.h`. Error
   **fatal** menghentikan GCC saat itu juga, jadi GCC tidak berkata apa-apa
   tentang sisa file.
2. Setelah itu diperbaiki, GCC membaca sisanya dan melaporkan tiga masalah lain
   sekaligus:
    - `implicit declaration of function 'Printf'; did you mean 'printf'?` di
      baris 14. C membedakan huruf besar dan kecil, jadi `Printf` bukan
      `printf`.
    - `expected ';' before 'printf'` di baris 14. Panggilan pertama tidak punya
      `;` di akhirnya. GCC baru menyadarinya saat sampai di kata berikutnya,
      `printf` di baris 15, jadi kolomnya menunjuk tepat setelah `)`.
    - `missing terminating " character` di baris 15. String kedua tidak punya
      penutup `"`.

Versi yang berfungsi:

```c
// Homework 07, problem 3 -- solution.
//
// Fixes:
//   1. <studio.h> corrected to <stdio.h>.
//   2. Printf corrected to printf (C is case sensitive).
//   3. Missing ; added after the first call.
//   4. Closing " added to the second string.

#include <stdio.h>

int main(void) {
    printf("Halfway there\n");
    printf("All good now.\n");
    return 0;
}
```

(Pertahankan kedua baris `printf` atau hapus yang pertama. Selama file bisa
di-compile dengan bersih dan baris output terakhir adalah `All good now.`, itu
sudah benar.)

**Kesalahan umum.**

- Memperbaiki satu hal lalu menjalankan `.exe` yang lama tanpa meng-compile
  lagi. Kalau GCC gagal, tidak ada `.exe` baru, dan `.\fix.exe` entah tidak ada
  atau masih sisa dari compile sebelumnya.
- Memperbaiki `Printf` dengan mengarang nama lain. `stdio.h` hanya punya
  nama-nama yang dimilikinya. Kalau ragu, ketik nama pelan-pelan dan periksa
  terhadap buku, atau ikuti saran `did you mean` dari GCC.

## Tantangan — Cerita tiga baris

**Soal.** Tulis cerita mikro tiga baris (pembuka, masalah, penyelesaian)
dengan blok baris komentar `//` di bagian atas yang menjelaskan ceritanya.

**Cara berpikir.** Dua bahan yang sudah kamu tahu: baris `//` untuk komentar
dan `printf` (atau `puts`) untuk output. Sketsa ceritanya dulu dalam bahasa
biasa, lalu ubah setiap baris menjadi panggilan `printf` yang diakhiri `\n`.

**Solusi yang dikerjakan.**

```c
// Homework 07, challenge -- solution.
//
// The exact story is up to the reader. This is one example.

// A small story about a player who walks into a cave, finds a locked
// chest, and remembers a riddle that lets her open it.

#include <stdio.h>

int main(void) {
    printf("A lone player walked into the cave and saw a chest.\n");
    printf("The chest was locked, and the key was nowhere in sight.\n");
    printf("She remembered the riddle on the wall and spoke the password.\n");
    return 0;
}
```

**Kesalahan umum.**

- Lupa `//` pada baris komentar. Maka GCC mencoba membacanya sebagai kode. Kalau
  letaknya di atas `#include`, hasilnya deretan panjang error, yang pertama
  `unknown type name 'A'`: baris yang dimulai dengan sebuah kata terlihat bagi C
  seperti awal sebuah deklarasi. Seperti biasa, error pertama adalah yang perlu
  dibaca.
- Menulis apostrof di baris komentar tanpa `//`, misalnya `the player's chest`.
  Di luar komentar, `'` memulai sebuah karakter, dan GCC mengeluh
  `missing terminating ' character`.

## Selesai?

Kalau setiap soal bisa di-compile dengan bersih, kamu sudah menyelesaikan bab
pertamamu. Tiga bab berikutnya melengkapi dasar-dasar terminal: **komentar**
untuk meninggalkan catatan, **perintah cetak** untuk menampilkan hal-hal persis
seperti yang kamu inginkan, dan **membaca error dan warning compiler** untuk saat
ada yang salah.
