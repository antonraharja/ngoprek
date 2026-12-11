# 20. Pola loop — Solusi PR

File solusi `.c` ada di `exercises/20/homework/solutions/`.

## Soal 1 — Faktorial

**Soal.** Kalikan 1 sampai 20 lalu cetak hasilnya.

**Cara berpikir.** Ini pola mengakumulasi dengan `*=`, bukan `+=`. Nilai
awalnya `1`, nilai netral untuk perkalian. Hasilnya punya 19 digit,
sedangkan `int` berhenti di 2147483647 (Bab 11), jadi hasil kalinya
butuh `long long`, dicetak dengan `%lld`.

**Solusi yang dikerjakan.**

```c
// Homework 20, problem 1 -- solution.
//
// Accumulate with *= instead of +=. The product starts at 1, because
// starting at 0 would make every product 0. 20! is far larger than
// the largest int, so the product is a long long.

#include <stdio.h>

int main(void) {
    long long product = 1;

    for (int i = 1; i <= 20; i++) {
        product *= i;
    }

    printf("20! = %lld\n", product);
    return 0;
}
```

Output:

    20! = 2432902008176640000

**Kesalahan umum.**

- Memulai hasil kali dari `0`. Setiap perkalian membuatnya tetap `0`, dan
  program mencetak `20! = 0`.
- Memakai `int`. Hasil kalinya melewati `int` terbesar di 13!, dan
  hasilnya salah. Di Linux program ini mencetak `20! = -2102132736`. GCC
  tidak memberi warning: overflow-nya terjadi saat program berjalan.
- Mencetak `long long` dengan `%d`. GCC memberi warning bahwa `%d`
  mengharapkan `int`.

## Soal 2 — Menghitung jenis karakter

**Soal.** Hitung huruf, digit, dan spasi di satu baris.

**Cara berpikir.** Pola menghitung, tiga kali, dalam satu loop atas
string. Setiap karakter paling banyak satu dari tiga jenis itu, jadi satu
rantai `if` / `else if` sudah cukup. `isalpha` dan `isdigit` dari
`<ctype.h>` (Bab 13) melakukan tesnya; spasi dibandingkan langsung.

**Solusi yang dikerjakan.**

```c
// Homework 20, problem 2 -- solution.
//
// One loop over the characters, one counter per kind. A character is
// at most one kind, so the tests form one if / else if chain.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int letters = 0;
    int digits = 0;
    int spaces = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            letters++;
        } else if (isdigit(line[i])) {
            digits++;
        } else if (line[i] == ' ') {
            spaces++;
        }
    }

    printf("%d letters, %d digits, %d spaces\n", letters, digits, spaces);
    return 0;
}
```

    Text: Room 42, floor 3
    9 letters, 3 digits, 3 spaces

Koma bukan salah satu dari tiga jenis itu, jadi tidak ada counter yang
berubah untuknya.

**Kesalahan umum.**

- Mendeklarasikan counter di dalam loop. Setiap putaran akan memulainya
  dari `0` lagi, dan GCC berhenti di `printf` sesudah loop dengan
  `'letters' undeclared`.
- Melewatkan baris `strcspn`. Tanpa baris itu, baris baru menjadi
  karakter terakhir `line`; di sini itu tidak mengubah hitungannya, tapi
  tes untuk "karakter lainnya" akan ikut menghitungnya.

## Soal 3 — Huruf ganda

**Soal.** Temukan karakter pertama yang diikuti karakter yang sama.

**Cara berpikir.** Pola mencari dengan flag. Setiap putaran membandingkan
`word[i]` dengan karakter sesudahnya, `word[i + 1]`. Pada kecocokan
pertama, simpan posisinya, set flag-nya, lalu `break`. Sesudah loop,
flag menentukan baris mana yang dicetak.

Membaca `word[i + 1]` aman: loop hanya berjalan selama `word[i]` bukan
`'\0'`, jadi `i + 1` paling jauh adalah posisi `'\0'`, yang masih di
dalam string. Di huruf terakhir, `word[i + 1]` adalah `'\0'`, dan huruf
tidak pernah sama dengan `'\0'`.

**Solusi yang dikerjakan.**

```c
// Homework 20, problem 3 -- solution.
//
// Compare each character with the next one. word[i + 1] is safe to
// read: word[i] is not '\0', so word[i + 1] is at most the '\0' at the
// end, and a letter never equals '\0'.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";
    bool found = false;
    size_t position = 0;

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    for (size_t i = 0; word[i] != '\0'; i++) {
        if (word[i] == word[i + 1]) {
            found = true;
            position = i;
            break;
        }
    }

    if (found) {
        printf("Double '%c' at position %zu\n", word[position], position);
    } else {
        puts("No double letter.");
    }
    return 0;
}
```

    Word: bookkeeper
    Double 'o' at position 1

    Word: keiko
    No double letter.

`bookkeeper` punya tiga huruf ganda, `oo`, `kk`, dan `ee`. `break`
berhenti di yang pertama.

**Kesalahan umum.**

- Lupa `break`. Loop berjalan terus, dan `position` berakhir di huruf
  ganda terakhir, `ee` di posisi 6.
- Membandingkan dengan karakter sebelumnya, `word[i - 1]`, mulai dari
  `i = 0`. Itu membaca `word[-1]`, yang ada di luar array. Kalau kamu
  membandingkan ke belakang, mulai loop-nya dari `i = 1`.
- Mencetak `position` tanpa memeriksa `found`. Untuk `keiko` program
  akan mencetak `Double 'k' at position 0`.

## Soal 4 — Inisial

**Soal.** Susun string berisi inisial huruf besar dari nama lengkap.

**Cara berpikir.** Pola menyusun teks. Sebuah `size_t len` menghitung
inisial sejauh ini dan menjadi indeks inisial berikutnya. Tes untuk
inisial punya dua bagian: karakternya huruf, dan ia karakter pertama atau
datang sesudah spasi. Sebelum menambahkan, periksa apakah masih ada
tempat: `initials` menampung 10 karakter, salah satunya `'\0'`.

**Solusi yang dikerjakan.**

```c
// Homework 20, problem 4 -- solution.
//
// len counts the initials so far and is also the index where the next
// one goes. The check at the top of the loop keeps one place free for
// the '\0' that is written after each letter.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char initials[10] = "";
    size_t len = 0;

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (size_t i = 0; name[i] != '\0'; i++) {
        if (len == sizeof(initials) - 1) {
            break;
        }
        if (isalpha(name[i]) && (i == 0 || name[i - 1] == ' ')) {
            initials[len] = toupper(name[i]);
            len++;
            initials[len] = '\0';
        }
    }

    printf("Initials: %s\n", initials);
    return 0;
}
```

    Full name: keiko ana tanaka
    Initials: KAT

`(i == 0 || name[i - 1] == ' ')` mengandalkan evaluasi short-circuit
(Bab 17). Saat `i` bernilai `0`, sisi kirinya benar dan `name[i - 1]`
tidak pernah dibaca, jadi program tidak pernah melihat `name[-1]`.

Nama dengan lebih dari sembilan kata menghasilkan sembilan inisial.
Dengan input `" a b c d e f g h i j k"`, program mencetak
`Initials: ABCDEFGHI`.

**Kesalahan umum.**

- Membuang `i == 0`. Huruf pertama tidak didahului spasi, jadi inisial
  pertamanya hilang: `AT`, bukan `KAT`.
- Membuang `len++`. Setiap inisial ditulis ke posisi 0 lalu ditimpa
  `'\0'` di baris berikutnya, jadi program mencetak `Initials: ` yang
  kosong.
- Tidak memeriksa tempat. Dengan nama yang cukup panjang, loop menulis
  melewati ujung `initials`. GCC tidak memberi warning, dan program bisa
  mencetak sampah atau crash.
- Mendeklarasikan `len` sebagai `int` dan mengetes
  `len < sizeof(initials) - 1`. GCC memberi warning tentang
  membandingkan nilai signed dan unsigned.

## Tantangan — Catatan suhu

**Soal.** Baca suhu sampai baris kosong atau akhir input, lewati baris
yang salah, lalu cetak jumlah, terendah, tertinggi, rata-rata, dan
banyaknya yang di bawah nol.

**Cara berpikir.** Mulai dari loop sentinel di
`exercises/20/06-sentinel.c`:

1. Baca satu baris. Di akhir input atau di baris kosong, keluar dari
   loop.
2. Kalau `sscanf` tidak menemukan angka, cetak `Skipped.` lalu
   `continue`.
3. Kalau menemukan, perbarui lima variabel: terendah, tertinggi, counter
   di bawah nol, total, dan jumlah bacaan.

Terendah dan tertinggi mulai dari bacaan pertama. `count == 0` benar
tepat satu kali, untuk bacaan valid pertama, jadi ia berperan seperti
`day == 1` di `exercises/20/02-min-max.c`. Itu hanya berhasil kalau
`count++` datang **sesudah** kedua pemeriksaan itu.

**Solusi yang dikerjakan.**

```c
// Homework 20, challenge -- solution.
//
// A sentinel loop that counts, accumulates, tracks the lowest and the
// highest, and counts the readings below zero. lowest and highest take
// the first reading (count == 0), not a made-up starting number.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int count = 0;
    int total = 0;
    int lowest = 0;
    int highest = 0;
    int below_zero = 0;

    while (true) {
        printf("Temperature: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (line[0] == '\n') {
            break;
        }

        int temp = 0;
        if (sscanf(line, "%d", &temp) != 1) {
            puts("Skipped.");
            continue;
        }

        if (count == 0 || temp < lowest) {
            lowest = temp;
        }
        if (count == 0 || temp > highest) {
            highest = temp;
        }
        if (temp < 0) {
            below_zero++;
        }
        total += temp;
        count++;
    }

    if (count == 0) {
        puts("No readings.");
    } else {
        printf("%d readings\n", count);
        printf("lowest %d, highest %d\n", lowest, highest);
        printf("average %.1f\n", (double) total / count);
        printf("%d below zero\n", below_zero);
    }
    return 0;
}
```

    Temperature: 4
    Temperature: -2
    Temperature: abc
    Skipped.
    Temperature: 9
    Temperature: -4
    Temperature: 4
    Temperature: 
    5 readings
    lowest -4, highest 9
    average 2.2
    2 below zero

Totalnya 4 - 2 + 9 - 4 + 4 = 11, dan 11 / 5 = 2,2. Dengan baris kosong
sebagai jawaban pertama, program mencetak `No readings.`.

**Kesalahan umum.**

- Memulai `lowest` dan `highest` dari `0`. Untuk catatan yang isinya
  hari hangat saja, seperti `12`, `15`, `9`, yang terendah keluar sebagai
  `0`.
- Menaruh `count++` sebelum pemeriksaan terendah dan tertinggi.
  `count == 0` tidak pernah benar, dan nilai awal karangan `0` ikut
  bertanding lagi.
- Membagi tanpa cast. `double average = total / count;` menghasilkan
  `2.0`: `11 / 5` dibagi sebagai dua nilai `int`, hasilnya `2`, sebelum
  hasilnya menjadi `double`.
- Menghitung rata-rata saat `count` bernilai `0`. Pemeriksaan
  `if (count == 0)` datang lebih dulu, jadi pembagiannya hanya berjalan
  kalau ada setidaknya satu bacaan.

## Selesai?

Itu akhir bab-bab Bagian 4. Programmu sekarang bisa memutuskan dengan
`if` dan `switch`, menggabungkan kondisi dengan `&&`, `||`, dan `!`,
mengulang dengan `while`, `for`, dan `do ... while`, membuat nested loop,
dan memakai pola loop dari bab ini. Bagian 4 punya dua mini-proyek:
[Tebak Angka](project-03-number-guess.html) dan
[Batu-Gunting-Kertas](project-rock-paper-scissors.html).
