# 10. Membaca error dan warning compiler — Solusi PR

File solusi `.c` ada di `exercises/10/homework/solutions/`. Soal-soal ini
melatih *siklus*: compile, baca pesan pertama, perbaiki satu hal, compile lagi.

## Soal 1 — Namai error-nya

**Soal.** Identifikasi error-nya, lalu perbaiki.

**Cara berpikir.** Compile file-nya, baca pesan pertama, dan cocokkan dengan
salah satu pesan di bab ini. Starter-nya adalah:

```c
// Homework 10, problem 1.
// Compile it, read the first error, and write which error from this
// chapter it is in a comment at the bottom. Then fix it so it greets
// Keiko.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o name exercises/10/homework/01-name-the-error.c
// Run:     .\name.exe

int main(void) {
    printf("Hello, %s!\n", "Keiko");
    return 0;
}
```

Saat di-compile, hasilnya:

    exercises/10/homework/01-name-the-error.c: In function 'main':
    exercises/10/homework/01-name-the-error.c:10:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
       10 |     printf("Hello, %s!\n", "Keiko");
          |     ^~~~~~
    exercises/10/homework/01-name-the-error.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
      +++ |+#include <stdio.h>
        1 | // Homework 10, problem 1.
    exercises/10/homework/01-name-the-error.c:10:5: warning: incompatible implicit declaration of built-in function 'printf' [-Wbuiltin-declaration-mismatch]
       10 |     printf("Hello, %s!\n", "Keiko");
          |     ^~~~~~
    exercises/10/homework/01-name-the-error.c:10:5: note: include '<stdio.h>' or provide a declaration of 'printf'

`printf` dieja dengan benar, jadi ini bukan typo. Nama yang dieja benar tapi
tidak dikenal GCC berarti `#include` yang memperkenalkannya hilang, dan note-nya
menyebutkan yang mana. Sebuah perbaikan:

```c
// Homework 10, problem 1 -- solution.
//
// Fix: added #include <stdio.h>.

#include <stdio.h>

int main(void) {
    printf("Hello, %s!\n", "Keiko");
    return 0;
}

// error: implicit declaration of function 'printf'
// Cause: #include <stdio.h> was missing.
```

Output:

    Hello, Keiko!

**Kesalahan umum.**

- Membaca `warning:` dan `note:` kedua sebagai masalah terpisah. Keduanya
  tentang baris yang sama dan penyebab yang sama. Satu baris `#include`
  menghilangkan keempat pesan itu.
- Menaruh `#include` di dalam `main`. Tempatnya di bagian atas file, sebelum
  `int main(void)`.

## Soal 2 — Perbaiki tanda kutipnya

**Soal.** Perbaiki string yang tidak ditutup. GCC melaporkan:

    exercises/10/homework/02-fix-the-quote.c: In function 'main':
    exercises/10/homework/02-fix-the-quote.c:9:10: warning: missing terminating " character
        9 |     puts("A wizard is never late.);
          |          ^
    exercises/10/homework/02-fix-the-quote.c:9:10: error: missing terminating " character
        9 |     puts("A wizard is never late.);
          |          ^~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/10/homework/02-fix-the-quote.c:10:5: error: expected expression before 'return'
       10 |     return 0;
          |     ^~~~~~
    exercises/10/homework/02-fix-the-quote.c:10:14: error: expected ';' before '}' token
       10 |     return 0;
          |              ^
          |              ;
       11 | }
          | ~

**Cara berpikir.** Hanya pesan pertama yang penting. Dua pesan lainnya tentang
baris 10, yang sebenarnya tidak salah; GCC bingung karena `);` di baris 9 ikut
menjadi bagian dari string yang rusak.

**Solusi yang dikerjakan.**

```c
// Homework 10, problem 2 -- solution.
//
// Fix: closing " added before the ).

#include <stdio.h>

int main(void) {
    puts("A wizard is never late.");
    return 0;
}
```

Satu-satunya perubahan adalah penutup `"` yang hilang sebelum `)`.

**Kesalahan umum.**

- Menambahkan tanda kutip setelah `)` atau `;`. Tanda kutip penutup ada di
  akhir *teks*, sebelum tanda kurung penutup. Kalau tidak, `)` atau `;` menjadi
  bagian dari string, dan GCC tetap melaporkan error.
- Mencoba memperbaiki baris 10 karena dua error menyebutnya. Perbaiki pesan
  pertama, compile lagi, dan lihat apa yang tersisa.

## Soal 3 — Perbaiki typo-nya

**Soal.** Nama fungsi yang salah eja menyebabkan error `implicit declaration`.

**Solusi yang dikerjakan.** Starter-nya punya `pritnf("Fixed!\n");`. Pesannya
menyebut pelakunya dan menyarankan perbaikannya:

    exercises/10/homework/03-fix-the-typo.c: In function 'main':
    exercises/10/homework/03-fix-the-typo.c:9:5: error: implicit declaration of function 'pritnf'; did you mean 'printf'? [-Wimplicit-function-declaration]
        9 |     pritnf("Fixed!\n");
          |     ^~~~~~
          |     printf

Perbaiki ejaannya:

```c
// Homework 10, problem 3 -- solution.
//
// Fix: pritnf corrected to printf.

#include <stdio.h>

int main(void) {
    printf("Fixed!\n");
    return 0;
}
```

**Kesalahan umum.**

- Menambahkan `#include` lain supaya error-nya hilang. Header-nya sudah ada.
  Ketika GCC menyarankan `did you mean 'printf'?`, perbaikannya hampir selalu
  fungsi yang sebenarnya dieja dengan benar.

## Soal 4 — Perbaiki warning-nya

**Soal.** File-nya bisa di-compile, tapi dengan dua warning. Starter-nya
adalah:

```c
// Homework 10, problem 4. This file compiles, but with two warnings.
// Fix both, so that it compiles with no warnings and prints:
//   Keiko has 95 HP
//   Accuracy: 90%
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o warnings exercises/10/homework/04-fix-the-warnings.c
// Run:     .\warnings.exe

#include <stdio.h>

int main(void) {
    printf("%s has %d HP\n", "Keiko", "95");
    printf("Accuracy: %d%\n", 90);
    return 0;
}
```

GCC mencetak:

    exercises/10/homework/04-fix-the-warnings.c: In function 'main':
    exercises/10/homework/04-fix-the-warnings.c:12:21: warning: format '%d' expects argument of type 'int', but argument 3 has type 'char *' [-Wformat=]
       12 |     printf("%s has %d HP\n", "Keiko", "95");
          |                    ~^                 ~~~~
          |                     |                 |
          |                     int               char *
          |                    %s
    exercises/10/homework/04-fix-the-warnings.c:13:26: warning: unknown conversion type character '\x0a' in format [-Wformat=]
       13 |     printf("Accuracy: %d%\n", 90);
          |                          ^~

**Cara berpikir.** Tangani satu per satu.

- Warning pertama: `%d` menginginkan angka, tapi `"95"` adalah string.
  Kalimatnya membicarakan jumlah HP, jadi hapus tanda kutipnya.
- Warning kedua: `%` setelah `%d` memulai penanda baru, dan karakter
  sesudahnya adalah baris baru, yang ditulis GCC sebagai `'\x0a'`. Baris baru
  bukan huruf penanda. Untuk mencetak tanda persen, tulis `%%`.

**Solusi yang dikerjakan.**

```c
// Homework 10, problem 4 -- solution.
//
// Fixes:
//   1. "95" changed to 95, a number for %d.
//   2. The lone % before \n changed to %%.

#include <stdio.h>

int main(void) {
    printf("%s has %d HP\n", "Keiko", 95);
    printf("Accuracy: %d%%\n", 90);
    return 0;
}
```

Output:

    Keiko has 95 HP
    Accuracy: 90%

**Kesalahan umum.**

- Menjalankan program setelah ada warning dan menganggapnya selesai.
  Starter-nya memang bisa dibuat, tapi baris pertama mencetak angka yang tidak
  bermakna alih-alih `95`, dan apa yang dilakukan baris kedua bergantung pada
  library C-nya. Warning adalah laporan bug, bukan saran.
- Memperbaiki warning pertama dengan mengganti `%d` menjadi `%s`. Warning-nya
  hilang dan teksnya tercetak benar, tapi nilainya adalah angka, dan angka
  pasangannya `%d`.

## Tantangan — Tiga sekaligus

**Soal.** Tiga kesalahan, diperbaiki satu per satu.

**Cara berpikir.** Compile, perbaiki error pertama, compile lagi. Starter-nya
adalah:

```c
// Homework 10, challenge. Three bugs: a missing semicolon, an
// unfinished string, and a misspelled main. Fix them one at a time,
// compiling after each fix, until the program prints:
//   Starting up
//   Working
//   done
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o three exercises/10/homework/05-three-in-a-row.c
// Run:     .\three.exe

#include <stdio.h>

int mian(void) {
    puts("Starting up")
    puts("Working");
    puts("done);
    return 0;
}
```

Compile pertama:

    exercises/10/homework/05-three-in-a-row.c: In function 'mian':
    exercises/10/homework/05-three-in-a-row.c:14:24: error: expected ';' before 'puts'
       14 |     puts("Starting up")
          |                        ^
          |                        ;
       15 |     puts("Working");
          |     ~~~~
    exercises/10/homework/05-three-in-a-row.c:16:10: warning: missing terminating " character
       16 |     puts("done);
          |          ^
    exercises/10/homework/05-three-in-a-row.c:16:10: error: missing terminating " character
       16 |     puts("done);
          |          ^~~~~~~
    exercises/10/homework/05-three-in-a-row.c:17:5: error: expected expression before 'return'
       17 |     return 0;
          |     ^~~~~~
    exercises/10/homework/05-three-in-a-row.c:17:14: error: expected ';' before '}' token
       17 |     return 0;
          |              ^
          |              ;
       18 | }
          | ~
    exercises/10/homework/05-three-in-a-row.c:18:1: warning: control reaches end of non-void function [-Wreturn-type]
       18 | }
          | ^

Pesan pertama adalah `;` yang hilang di baris 14. Tambahkan dan compile lagi.
`;` ditambahkan di ujung baris, jadi nomor barisnya tidak berubah, dan sisa
daftarnya sama seperti sebelumnya: string yang tidak ditutup di baris 16 dan
akibat-akibatnya. Warning terakhir, `control reaches end of non-void
function`, juga akibat dari string itu: GCC kehilangan `return 0;` yang ikut
masuk ke dalam string yang rusak.

Tambahkan penutup `"` dan compile lagi. Sekarang tidak ada baris `In function`
dan tidak ada nomor baris di file-mu:

    ...ld.exe: ...libmingw32.a(lib64_libmingw32_a-crtexewin.o): in function `main':
    ...crtexewin.c:66:(.text.startup+0xb3): undefined reference to `WinMain'
    collect2.exe: error: ld returned 1 exit status

Kodenya berhasil di-compile; linker tidak menemukan `main`. Ganti `mian`
menjadi `main` untuk langkah terakhir. Siklusnya bekerja sebagaimana mestinya.

**Solusi yang dikerjakan.**

```c
// Homework 10, challenge -- solution.
//
// Fixes:
//   1. Missing ; added after the first puts call.
//   2. Closing " added to "done".
//   3. mian corrected to main.

#include <stdio.h>

int main(void) {
    puts("Starting up");
    puts("Working");
    puts("done");
    return 0;
}
```

Output:

    Starting up
    Working
    done

**Kesalahan umum.**

- Memperbaiki semuanya sekaligus dan kehilangan jejak perubahan mana yang
  berpengaruh. Satu error, satu perbaikan, compile lagi, bahkan ketika kamu
  pikir kamu melihat semuanya.
- Tidak melihat `main` yang salah eja saat membaca kode dengan mata. `mian`
  mudah terlewat. GCC tidak melewatkannya, tapi baru melaporkannya setelah
  error lainnya hilang.

## Selesai?

Itulah akhir dari Bagian 2. Kamu bisa menginstal GCC dan membuat program,
mencetak tepat apa yang kamu inginkan, memberi komentar pada kode, dan membaca
error dan warning GCC. Mini-proyek Bagian 2, Banner Nama, memanfaatkan `puts`
dan `printf` untuk membangun gambar dari teks. Lalu Bagian 3 membahas
variabel, angka, string, dan input.
