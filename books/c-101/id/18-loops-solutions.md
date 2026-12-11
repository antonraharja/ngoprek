# 18. Loop — Solusi PR

File solusi `.c` ada di `exercises/18/homework/solutions/`.

## Soal 1 — Naik dan turun

**Soal.** Bilangan genap dari 2 sampai 20 dengan `for`, lalu dari 20
turun ke 2 dengan `while`.

**Cara berpikir.** Temukan tiga bagian setiap loop: di mana mulainya,
kapan berhentinya, bagaimana bergeraknya. Naik: mulai dari 2, berhenti
setelah 20, tambah 2. Turun: mulai dari 20, berhenti setelah 2, kurangi
2. Di `for`, ketiganya masuk ke header. Di `while`, awalnya ditaruh
sebelum loop, kondisinya di dalam tanda kurung, dan langkahnya di akhir
blok.

**Solusi yang dikerjakan.**

```c
// Homework 18, problem 1 -- solution.
//
// The for loop starts at 2 and adds 2 each round; i <= 20 keeps the
// 20. The while loop needs its counter declared before the loop and
// changed at the end of the body, or it never stops.

#include <stdio.h>

int main(void) {
    for (int i = 2; i <= 20; i += 2) {
        printf("%d ", i);
    }
    printf("\n");

    int n = 20;
    while (n >= 2) {
        printf("%d ", n);
        n -= 2;
    }
    printf("\n");
    return 0;
}
```

Output:

    2 4 6 8 10 12 14 16 18 20
    20 18 16 14 12 10 8 6 4 2

**Kesalahan umum.**

- `i < 20` alih-alih `i <= 20`. Baris pertama berhenti di 18.
- Lupa `n -= 2;` di `while`. `n` tetap 20, dan program mencetak `20`
  sampai kamu menekan Ctrl + C.
- Menulis `n - 2;` alih-alih `n -= 2;`. Itu menghitung sebuah nilai lalu
  membuangnya; GCC memberi warning `statement with no effect`, dan loop
  tidak pernah berhenti.
- Menambah 1 dan melewati bilangan ganjil dengan `continue`. Itu bisa,
  tapi langkah 2 mengatakan hal yang sama dengan kode lebih sedikit.

## Soal 2 — Kelebihan satu

**Soal.** Tabel 7 mulai di angka yang salah dan berhenti di angka yang
salah.

**Cara berpikir.** Jalankan dan periksa baris pertama dan terakhir,
seperti saran bab ini. Baris pertama `7 x 0 = 0` dan terakhir
`7 x 9 = 63`. Loop-nya berjalan sepuluh putaran, tapi dengan `i` dari 0
sampai 9. Angkanya untuk manusia, jadi pakai bentuk "mulai dari 1, pakai
`<=`": `i = 1` dan `i <= 10`.

**Solusi yang dikerjakan.**

```c
// Homework 18, problem 2 -- solution.
//
// The loop started at 0 and stopped before 10, so it printed 7 x 0 to
// 7 x 9: ten lines, but the wrong ten. Starting at 1 and keeping 10
// with <= gives 7 x 1 to 7 x 10.

#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 10; i++) {
        printf("7 x %d = %d\n", i, 7 * i);
    }
    return 0;
}
```

Output:

    7 x 1 = 7
    7 x 2 = 14
    7 x 3 = 21
    7 x 4 = 28
    7 x 5 = 35
    7 x 6 = 42
    7 x 7 = 49
    7 x 8 = 56
    7 x 9 = 63
    7 x 10 = 70

**Kesalahan umum.**

- Hanya memperbaiki awalnya: `i = 1; i < 10`. Sekarang mulainya benar
  tapi berhenti di `7 x 9`, dan hanya ada sembilan baris.
- Hanya memperbaiki akhirnya: `i = 0; i <= 10`. Sebelas baris, mulai
  dari `7 x 0`.
- Membiarkan loop-nya dan mencetak `i + 1`. Output-nya benar, tapi
  loop-nya sekarang mengatakan sesuatu yang berbeda dari yang
  dikerjakannya, dan dari situlah bug berikutnya masuk.

## Soal 3 — Huruf berjarak

**Soal.** Cetak sebuah kata dalam huruf besar dengan satu spasi di
antara huruf-hurufnya.

**Cara berpikir.** Telusuri kata itu dengan
`for (size_t i = 0; word[i] != '\0'; i++)`. Mencetak `"%c "` untuk
setiap huruf menyisakan spasi setelah huruf terakhir. Balik caranya:
spasi ditaruh di *depan* setiap huruf kecuali yang pertama. Huruf
pertama ada di posisi 0, jadi cetak spasinya saat `i > 0`. `toupper`
memberikan huruf besarnya, yang dicetak dengan `%c`.

**Solusi yang dikerjakan.**

```c
// Homework 18, problem 3 -- solution.
//
// The loop stops at the '\0' that ends the word. A space goes in
// front of every letter except the first, so there is none after the
// last one.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    for (size_t i = 0; word[i] != '\0'; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%c", toupper(word[i]));
    }
    printf("\n");
    return 0;
}
```

Dengan mengetik `Keiko`, output-nya:

    Word: Keiko
    K E I K O

**Kesalahan umum.**

- Melewatkan baris `strcspn`. Baris baru lalu menjadi karakter terakhir
  `word`; loop mencetak spasi dan baris baru itu, dan output-nya diakhiri
  baris kosong tambahan.
- `for (int i = 0; i < strlen(word); i++)`. Ini bisa jalan, tapi GCC
  memberi warning karena membandingkan `int` dengan `size_t`
  (`-Wsign-compare`).
- Mencetak hasil `toupper` dengan `%s`. Hasilnya satu karakter, jadi
  penandanya `%c`.

## Soal 4 — Pilih level

**Soal.** Tanyakan level dari 1 sampai 5 sampai jawabannya valid;
berhenti saat input-nya habis.

**Cara berpikir.** Ini bentuk `exercises/18/07-ask-until-valid.c`:
pertanyaannya harus diajukan sebelum bisa diperiksa, jadi pemeriksaannya
di bawah, dalam `do ... while`. Ada tiga hal yang menentukan apa yang
terjadi setelah setiap jawaban:

1. `fgets` mengembalikan `NULL`: input-nya sudah habis. Cetak pesannya
   lalu `return 1;`.
2. Barisnya berisi bilangan bulat dari 1 sampai 5: `valid` benar, dan
   loop berhenti.
3. Selain itu: cetak pesannya dan putar lagi.

**Solusi yang dikerjakan.**

```c
// Homework 18, problem 4 -- solution.
//
// The question has to be asked once before the answer can be checked,
// so the check sits at the bottom, in do ... while. fgets gives NULL
// when the input has ended; without that check the loop would ask
// forever.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int level = 0;
    bool valid = false;

    do {
        printf("Level (1-5): ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo more input.\n");
            return 1;
        }
        valid = sscanf(line, "%d", &level) == 1 && level >= 1 && level <= 5;
        if (!valid) {
            printf("Levels go from 1 to 5.\n");
        }
    } while (!valid);

    printf("Starting level %d.\n", level);
    return 0;
}
```

Dengan mengetik `9`, `two`, dan `3`, output-nya:

    Level (1-5): 9
    Levels go from 1 to 5.
    Level (1-5): two
    Levels go from 1 to 5.
    Level (1-5): 3
    Starting level 3.

Dengan mengetik `0` lalu mengakhiri input-nya:

    Level (1-5): 0
    Levels go from 1 to 5.
    Level (1-5):
    No more input.

**Kesalahan umum.**

- Lupa titik koma setelah `while (!valid)`. GCC berhenti dengan
  `expected ';' before 'printf'`.
- `while (valid)` alih-alih `while (!valid)`. Loop berhenti setelah
  jawaban tidak valid pertama dan berputar lagi setelah jawaban valid,
  kebalikan dari yang diinginkan.
- Tidak memeriksa `NULL`. Saat Ctrl + D, program mencetak
  `Level (1-5): Levels go from 1 to 5.` berulang-ulang, karena `line`
  tetap berisi teks terakhirnya.
- Mendeklarasikan `valid` di dalam blok: `bool valid = sscanf(...)`.
  Kondisi setelah `while` ada di luar kurung kurawal dan tidak bisa
  melihatnya. GCC berhenti dengan
  `'valid' undeclared (first use in this function)`. Deklarasikan
  sebelum `do`.
- Memakai `atoi` alih-alih `sscanf`. `atoi("two")` bernilai 0, yang
  kebetulan di luar rentang, tapi `atoi` tidak bisa membedakan `0` yang
  sengaja diketik dari teks yang bukan angka.

## Tantangan — Panjang baris

**Soal.** Beri nomor setiap baris dan cetak panjangnya; tandai baris
yang terpotong, buang sisanya, dan hitung jumlah barisnya.

**Cara berpikir.** Mulai dari `exercises/18/06-read-lines.c` untuk loop
luarnya, dan dari `exercises/18/08-discard-rest.c` untuk kasus baris
terlalu panjang. Dengan `char line[11]`, `fgets` membaca paling banyak
10 karakter. Setelah setiap pembacaan, ada tiga kasus:

- **Baris baru ada di `line`.** Seluruh baris muat. Hapus baris barunya
  dan cetak panjangnya.
- **Tidak ada baris baru, dan karakter berikutnya adalah baris baru atau
  `EOF`.** Barisnya tepat 10 karakter (atau itu baris terakhir, tanpa
  baris baru). Tidak ada yang terpotong. Membaca satu karakter itu juga
  mengeluarkan baris baru yang menunggu dari antrean.
- **Tidak ada baris baru, dan karakter berikutnya adalah hal lain.**
  Barisnya terpotong. Terus baca dengan `getchar` sampai baris baru atau
  `EOF`.

Cabang `else` di `08-discard-rest.c` tidak bisa membedakan kasus kedua
dari yang ketiga; di sini sebuah `bool cut` mencatat yang mana, dan
pencetakannya dilakukan setelah keputusan itu.

**Solusi yang dikerjakan.**

```c
// Homework 18, challenge -- solution.
//
// fgets keeps the newline only when the whole line fit. Without a
// newline, the next character tells what happened: a newline or the
// end of the input means the line was exactly 10 characters long;
// anything else means it was cut, and getchar reads the rest away.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[11] = "";
    int count = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        count++;
        bool cut = false;

        size_t end = strcspn(line, "\n");
        if (line[end] == '\n') {
            line[end] = '\0';
        } else {
            int c = getchar();
            if (c != '\n' && c != EOF) {
                cut = true;
            }
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
        }

        if (cut) {
            printf("%d: %s (cut)\n", count, line);
        } else {
            printf("%d: %s (%zu)\n", count, line, strlen(line));
        }
    }

    printf("%d lines\n", count);
    return 0;
}
```

Dengan mengetik `hello`, `Keiko Tanaka`, `0123456789`, dan satu baris
kosong, lalu mengakhiri input-nya:

    hello
    1: hello (5)
    Keiko Tanaka
    2: Keiko Tana (cut)
    0123456789
    3: 0123456789 (10)

    4:  (0)
    4 lines

**Kesalahan umum.**

- Menghilangkan seluruh cabang `else`. `Keiko Tanaka` lalu muncul
  sebagai dua baris, `2: Keiko Tana (10)` dan `3: ka (2)`, dan jumlahnya
  salah.
- Menandai setiap baris tanpa baris baru sebagai terpotong. `0123456789`
  lalu dilaporkan sebagai `(cut)` padahal tidak ada yang hilang.
- Menghilangkan `c != EOF` di loop pembuang. Kalau input-nya berakhir di
  tengah baris panjang, `getchar` mengembalikan `EOF` di setiap
  panggilan, dan loop-nya tidak pernah berhenti.
- Menyimpan hasil `getchar` di `char`. Pakai `int`, supaya `EOF` tidak
  tertukar dengan sebuah karakter.

## Selesai?

Sekarang kamu bisa mengulang kode dengan `while`, `for`, dan
`do ... while`, menghentikan atau melewati putaran dengan `break` dan
`continue`, menelusuri string, dan membaca input sampai habis. Bab
berikutnya, **Nested loop**, menaruh satu loop di dalam loop lain untuk
mencetak grid, tabel, dan bentuk.
