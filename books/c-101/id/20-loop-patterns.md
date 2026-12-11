# 20. Pola loop

Sebagian besar loop punya salah satu dari beberapa bentuk saja. Begitu
kamu mengenal namanya, kamu tidak perlu lagi menyusun setiap loop dari
nol, cukup pilih bentuk yang cocok dengan tugasnya. Bab ini membahas
delapan:

1. **Menghitung**: berapa banyak nilai yang lolos sebuah tes?
2. **Mengakumulasi**: total, dan dari situ rata-rata.
3. **Terendah dan tertinggi**: nilai terkecil dan terbesar sejauh ini.
4. **Mencari**: temukan yang cocok pertama, lalu berhenti.
5. **Menghitung karakter**: pola menghitung pada sebuah string.
6. **Menyusun teks**: menambahkan karakter ke string satu per satu.
7. **Sentinel**: membaca sampai baris kosong atau akhir input.
8. **Baca, validasi, ulangi**: tanya lagi sampai jawabannya benar.

Dua yang pertama memakai loop atas rentang angka, sisanya membaca dari
keyboard atau menelusuri sebuah string. Setiap contoh adalah program
lengkap di `exercises/20/`.

## 1 dan 2. Menghitung dan mengakumulasi

**Penghitung** (*counter*) adalah variabel yang mulai dari `0` dan naik
satu setiap kali sebuah tes lolos. **Akumulator** mulai dari nilai netral
dan menampung setiap nilai: `total += i` untuk jumlah. Keduanya mengikuti
tiga langkah yang sama:

- **sebelum** loop: tetapkan nilai awal,
- **di dalam** loop: perbarui,
- **sesudah** loop: pakai.

Ini `exercises/20/01-count-and-sum.c`:

```c
// Chapter 20 example: count, accumulate and average in one loop.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-sum exercises/20/01-count-and-sum.c
// Run:     ./count-sum

#include <stdio.h>

int main(void) {
    int count = 0;
    int total = 0;

    for (int i = 1; i <= 30; i++) {
        if (i % 3 == 0) {
            count++;
            total += i;
        }
    }

    printf("Multiples of 3 from 1 to 30: %d\n", count);
    printf("Their total: %d\n", total);
    if (count > 0) {
        printf("Their average: %.2f\n", (double) total / count);
    }
    return 0;
}
```

Output:

    Multiples of 3 from 1 to 30: 10
    Their total: 165
    Their average: 16.50

`if` di dalam loop adalah tesnya. `count++` dan `total += i` hanya
berjalan untuk 3, 6, 9, dan seterusnya.

Rata-ratanya butuh dua hal:

- **Cast sebelum membagi.** `total` dan `count` sama-sama `int`, jadi
  `total / count` adalah pembagian bilangan bulat dan hasilnya `16`.
  `(double) total / count` mengubah `total` menjadi `double` dulu,
  sehingga pembagiannya menyimpan pecahannya (Bab 12). Cast-nya harus
  datang sebelum pembagian: `(double) (total / count)` membagi dulu dan
  hasilnya `16.00`.
- **Periksa jumlahnya dulu.** Tanpa nilai sama sekali, `count` bernilai
  `0`, dan pembagian bilangan bulat dengan nol menghentikan program
  (Bab 16). `if (count > 0)` menjaganya. Di sini jumlahnya selalu 10,
  tapi kode yang sama yang membaca nilai dari pengguna bisa berakhir
  tanpa nilai.

Nilai awalnya bergantung pada operasinya. Jumlah mulai dari `0`. Hasil
kali mulai dari `1`: mulai dari `0` membuat setiap hasil kali menjadi
`0`.

## 3. Terendah dan tertinggi

Untuk mencari nilai terkecil, simpan variabel `lowest` dan ganti setiap
kali datang nilai yang lebih kecil. Pertanyaannya: apa isi `lowest`
sebelum nilai pertama? Ini `exercises/20/02-min-max.c`, yang membaca lima
suhu:

```c
// Chapter 20 example: lowest and highest value, starting from the first one.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o min-max exercises/20/02-min-max.c
// Run:     ./min-max

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const int DAYS = 5;
    char line[50] = "";
    int lowest = 0;
    int highest = 0;

    for (int day = 1; day <= DAYS; day++) {
        printf("Temperature on day %d: ", day);
        fgets(line, sizeof line, stdin);
        int temp = atoi(line);

        if (day == 1 || temp < lowest) {
            lowest = temp;
        }
        if (day == 1 || temp > highest) {
            highest = temp;
        }
    }

    printf("Lowest %d, highest %d\n", lowest, highest);
    return 0;
}
```

Satu minggu di musim dingin:

    Temperature on day 1: -3
    Temperature on day 2: -8
    Temperature on day 3: -1
    Temperature on day 4: -5
    Temperature on day 5: -12
    Lowest -12, highest -1

`day == 1 ||` menjadikan **nilai pertama** sebagai nilai awal untuk
keduanya. Mulai nilai kedua, `||` (Bab 17) lanjut ke perbandingannya.

Menggoda untuk memulai `highest` dari `0` dan membuang bagian
`day == 1`. Itu berhasil selama setidaknya satu nilai di atas `0`. Di
sini semua nilai di bawah nol, tidak ada yang pernah mengalahkan `0`, dan
program mencetak:

    Lowest -12, highest 0

`0` bukan salah satu suhunya. Nilai awal karangan bisa memenangkan
perbandingan; nilai nyata pertama tidak mungkin salah. Jadi: mulai dari
nilai pertama.

::: try-this
Jalankan `exercises/20/02-min-max.c` dengan lima suhu di atas. Lalu hapus
`day == 1 || ` dari kedua baris `if`, compile, dan jalankan lagi dengan
input yang sama.
:::

## 4. Mencari: temukan yang cocok pertama, lalu berhenti

Kalau kamu hanya butuh nilai **pertama** yang lolos tes, hentikan loop
dengan `break` begitu kamu menemukannya. Dua variabel membawa jawabannya
keluar dari loop: sebuah `bool` yang menyatakan apakah sesuatu ditemukan,
dan posisi tempat ia ditemukan. Ini `exercises/20/03-search.c`:

```c
// Chapter 20 example: search a line for the first digit with a found flag.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/20/03-search.c
// Run:     ./search

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    bool found = false;
    size_t position = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (isdigit(line[i])) {
            found = true;
            position = i;
            break;
        }
    }

    if (found) {
        printf("First digit: %c at position %zu\n", line[position], position);
    } else {
        puts("No digit in the text.");
    }
    return 0;
}
```

Dua kali jalan:

    Text: Room 42, floor 3
    First digit: 4 at position 5

    Text: no digits here
    No digit in the text.

Posisi dihitung dari `0`, jadi `4` di `Room 42` ada di posisi 5.

`found` adalah **flag**-nya. Ia mulai `false` dan menjadi `true` hanya di
dalam `if`. Sesudah loop, ia menjawab pertanyaan "apakah ada yang
cocok?", dan hanya kalau nilainya `true` barulah `position` berarti.
Tanpa flag, `position` akan bernilai `0` untuk "ditemukan di posisi 0"
maupun untuk "tidak ditemukan sama sekali".

`found` dan `position` dideklarasikan **sebelum** loop. Variabel yang
dideklarasikan di dalam kurung kurawal loop tidak ada lagi sesudah loop,
dan GCC berhenti dengan `'found' undeclared`.

Kadang pertanyaannya hanya "adakah digit?". Maka flag saja sudah menjadi
jawabannya, dan `position` bisa dibuang. Tetap pakai `break`: begitu flag
bernilai `true`, putaran berikutnya tidak bisa mengubah jawabannya.

## 5. Menghitung karakter di string

Pola menghitung bekerja di loop apa pun, termasuk loop atas string dari
Bab 18. Ini `exercises/20/04-count-vowels.c`:

```c
// Chapter 20 example: count the characters in a line that match a test.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o vowels exercises/20/04-count-vowels.c
// Run:     ./vowels

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int vowels = 0;
    int spaces = 0;

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        char c = tolower(line[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            vowels++;
        } else if (c == ' ') {
            spaces++;
        }
    }

    printf("%zu characters, %d vowels, %d spaces\n", strlen(line), vowels, spaces);
    return 0;
}
```

    Text: Keiko Tanaka likes C
    20 characters, 8 vowels, 3 spaces

Dua counter, satu loop. `tolower` (Bab 13) mengubah setiap karakter
menjadi huruf kecil satu kali, jadi tesnya butuh lima perbandingan, bukan
sepuluh. `else if` tepat di sini karena sebuah karakter tidak bisa
sekaligus huruf vokal dan spasi. Kalau dua tes bisa sama-sama benar untuk
nilai yang sama, pakai dua pernyataan `if` terpisah.

## 6. Menyusun teks satu karakter demi satu karakter

Bab 14 menyusun string dengan `snprintf`. Kalau setiap karakter hasilnya
bergantung pada sebuah tes, susun string-nya di dalam loop: simpan
variabel **panjang**, tulis karakter berikutnya di indeks itu, lalu
majukan panjangnya. `exercises/20/05-build-slug.c` mengubah judul menjadi
*slug*, bentuk huruf kecil yang dipisah tanda hubung yang dipakai di
alamat web:

```c
// Chapter 20 example: build a new string one character at a time.
// Letters and digits are kept in lower case, a space becomes '-',
// anything else is left out.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o slug exercises/20/05-build-slug.c
// Run:     ./slug

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    char slug[20] = "";
    size_t len = 0;

    printf("Title: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    for (size_t i = 0; line[i] != '\0'; i++) {
        if (len == sizeof(slug) - 1) {
            break;                  // slug is full: keep room for '\0'
        }

        char c = line[i];
        if (isalnum(c)) {
            slug[len] = tolower(c);
            len++;
        } else if (c == ' ') {
            slug[len] = '-';
            len++;
        }
        slug[len] = '\0';
    }

    printf("Slug: %s (%zu characters)\n", slug, len);
    return 0;
}
```

    Title: Hello, World 2026!
    Slug: hello-world-2026 (16 characters)

    Title: The Longest Title In This Whole Book
    Slug: the-longest-title-i (19 characters)

`isalnum` adalah satu tes lagi dari `<ctype.h>`: huruf atau digit. Tiga
hal membuat loop ini aman:

- **Dua indeks.** `i` menelusuri `line`; `len` menghitung karakter di
  `slug` dan sekaligus menjadi indeks tempat karakter berikutnya ditulis.
  Keduanya bergerak dengan kecepatan berbeda: koma dan `!` memajukan `i`
  tapi tidak `len`.
- **Tulis `'\0'` di setiap putaran.** `slug[len] = '\0'` sesudah setiap
  langkah menjaga `slug` selalu menjadi string yang lengkap, jadi isinya
  benar di mana pun loop berhenti.
- **Periksa tempatnya dulu.** `slug` menampung 20 karakter, dan salah
  satunya harus `'\0'`, jadi paling banyak 19 yang berupa teks. Saat
  `len` mencapai `sizeof(slug) - 1`, loop berhenti sebelum menulis
  melewati ujungnya. Jalan kedua menunjukkannya: slug-nya terpotong di
  19 karakter. Tanpa pemeriksaan itu, judul yang panjang akan menulis
  melewati ujung `slug`, dan tidak ada yang menghentikannya.

`len` bertipe `size_t`, tipe yang diberikan `sizeof` dan `strlen`
(Bab 13), jadi ia bisa dibandingkan dengan `sizeof(slug) - 1` tanpa
warning signedness dari Bab 18. Counter loop `i` bertipe `size_t`
dengan alasan yang sama.

## 7. Sentinel: membaca sampai habis

Sering kali program tidak tahu berapa banyak nilai yang akan datang.
**Sentinel** adalah input yang berarti "sudah, itu saja". Baris kosong
adalah sentinel yang baik untuk input per baris: pengguna menekan Enter
di baris kosong. Akhir input (Ctrl+D di baris baru, Bab 18) juga
harus mengakhiri loop. Ini `exercises/20/06-sentinel.c`:

```c
// Chapter 20 example: read scores until a blank line or the end of input.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sentinel exercises/20/06-sentinel.c
// Run:     ./sentinel

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int total = 0;
    int count = 0;

    puts("Enter scores from 1 to 100, one per line. A blank line ends.");

    while (true) {
        printf("Score: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;                  // end of input
        }
        if (line[0] == '\n') {
            break;                  // blank line: the sentinel
        }

        int score = 0;
        if (sscanf(line, "%d", &score) != 1 || score < 1 || score > 100) {
            puts("Skipped.");
            continue;
        }

        total += score;
        count++;
    }

    if (count > 0) {
        printf("%d scores, average %.2f\n", count, (double) total / count);
    } else {
        puts("No scores entered.");
    }
    return 0;
}
```

Satu sesi:

    Enter scores from 1 to 100, one per line. A blank line ends.
    Score: 80
    Score: abc
    Skipped.
    Score: 91
    Score: 150
    Skipped.
    Score: 74
    Score: 
    3 scores, average 81.67

Langkah demi langkah:

- **`while (true)`** (Bab 18) berulang sampai ada `break`. Loop ini punya dua jalan
  keluar, keduanya di awal badan loop, tepat sesudah pembacaan.
- **`fgets(...) == NULL`** adalah akhir input. `fgets` mengembalikan
  `NULL` kalau tidak ada lagi yang bisa dibaca, dan membiarkan `line`
  tidak berubah. Ctrl+D tidak memindahkan kursor ke baris baru, jadi
  `printf("\n")` yang melakukannya, sebelum hasilnya dicetak.
- **`line[0] == '\n'`** adalah baris kosong. `fgets` menyimpan baris
  barunya, jadi baris kosong hanyalah `"\n"`. Pemeriksaan ini datang
  sebelum `sscanf`: sentinel-nya berupa teks, bukan angka.
- **`sscanf(...) != 1`** menangkap `abc`, seperti di Bab 16. `||`
  menggabungkan pemeriksaan rentang, dan evaluasi short-circuit (Bab 17)
  berarti `score < 1` hanya dites setelah `sscanf` mengisi `score`.
- **`continue`** kembali ke prompt tanpa menjumlahkan atau menghitung
  nilai yang salah.

Di dalam loop ada pola-pola dari awal bab: `total` mengakumulasi dan
`count` menghitung, dan `count > 0` menjaga rata-ratanya.

Kenapa tidak memakai angka seperti `0` sebagai sentinel? Itu hanya
berhasil selama `0` tidak mungkin menjadi nilai nyata, dan itu mencampur
"tidak ada data lagi" dengan datanya sendiri. Baris kosong atau akhir
input tidak mungkin tertukar dengan skor.

## 8. Baca, validasi, ulangi

Pola terakhir menanyakan satu pertanyaan sampai jawabannya bisa diterima.
Loop-nya punya satu jalan keluar, jawaban yang valid, dan setiap jawaban
lain mencetak pesan lalu bertanya lagi. Ini `exercises/20/07-validate.c`:

```c
// Chapter 20 example: ask again until the answer is valid.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o validate exercises/20/07-validate.c
// Run:     ./validate

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int level = 0;

    while (true) {
        printf("Level (1 to 99): ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo level given.\n");
            return 1;
        }
        if (sscanf(line, "%d", &level) == 1 && level >= 1 && level <= 99) {
            break;
        }
        puts("That is not a level from 1 to 99.");
    }

    printf("Level set to %d\n", level);
    return 0;
}
```

    Level (1 to 99): abc
    That is not a level from 1 to 99.
    Level (1 to 99): 150
    That is not a level from 1 to 99.
    Level (1 to 99): 12
    Level set to 12

Dibandingkan dengan loop `do ... while` dari Bab 18, bentuk ini menaruh
tesnya di tengah badan loop. Dengan begitu ia bisa mencetak pesan untuk
jawaban yang salah dan tetap langsung keluar dari loop untuk jawaban yang
benar.

`level` dideklarasikan sebelum loop, karena dipakai sesudahnya. Tes
validnya adalah satu kondisi: `sscanf` menemukan angka **dan** angkanya
ada di rentang. `&&` berhenti di bagian pertama yang salah, jadi
rentangnya hanya diperiksa untuk angka yang berhasil dibaca.

::: warn
Loop validasi juga harus berhenti kalau input-nya habis. Tanpa
pemeriksaan `fgets(...) == NULL`, setiap `fgets` berikutnya gagal,
`line` tetap berisi jawaban salah yang terakhir, dan loop mencetak
pesannya selamanya. Hentikan program seperti itu dengan **Ctrl + C**. Di
sini, akhir input mengakhiri program dengan `No level given.`: `return
1;` di dalam loop langsung keluar dari `main` dan, seperti di Bab 18,
memberi tahu siapa pun yang menjalankan program bahwa program tidak
menyelesaikan tugasnya.
:::

::: try-this
Jalankan `exercises/20/07-validate.c`, ketik `abc`, lalu tekan Ctrl+D di
prompt berikutnya. Lalu jalankan
`exercises/20/06-sentinel.c`, ketik beberapa skor, dan akhiri dengan cara
yang sama, bukan dengan baris kosong.
:::

## Menggabungkan pola

Loop sungguhan menggabungkan bentuk-bentuk ini. Loop sentinel di atas
sudah menghitung dan mengakumulasi dalam satu putaran yang sama. Tambahkan
pola terendah dan tertinggi, dan loop yang sama memberi ringkasan
lengkap. Tantangan di PR melakukan persis itu. Dua mini-proyek di akhir
Bagian 4 juga memakai pola-pola ini: game Tebak Angka adalah loop
baca-validasi-ulangi dengan counter, dan Batu-Gunting-Kertas adalah loop
yang mencatat skor sampai pemain berhenti.

## PR

File PR ada di `exercises/20/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, dan mencetak satu baris pengganti. Ganti baris
itu dengan kodemu sendiri.

::: homework
### Soal 1 — Faktorial

Buka `exercises/20/homework/01-factorial.c`. Dengan pola mengakumulasi,
kalikan angka 1 sampai 20 lalu cetak:

    20! = 2432902008176640000

Hasilnya jauh lebih besar dari yang bisa ditampung `int`. Pakai
`long long` dan `%lld` (Bab 11).

### Soal 2 — Menghitung jenis karakter

Buka `exercises/20/homework/02-count-kinds.c`. Baca satu baris lalu
hitung huruf, digit, dan spasinya. Untuk `Room 42, floor 3` program
mencetak:

    9 letters, 3 digits, 3 spaces

### Soal 3 — Huruf ganda

Buka `exercises/20/homework/03-double-letter.c`. Baca satu kata dan cari
tempat pertama di mana karakter yang sama muncul dua kali berturut-turut.
Pakai flag found dan `break`. Untuk `bookkeeper` program mencetak:

    Double 'o' at position 1

dan untuk `keiko`:

    No double letter.

### Soal 4 — Inisial

Buka `exercises/20/homework/04-initials.c`. Baca nama lengkap dan susun
string berisi inisialnya dalam huruf besar, satu karakter demi satu
karakter, di sebuah `char initials[10]`. Sebuah huruf adalah inisial
kalau ia karakter pertama di baris itu atau datang tepat sesudah spasi.
Berhenti menambahkan kalau array-nya sudah penuh. Untuk `keiko ana
tanaka` program mencetak:

    Initials: KAT

### Tantangan — Catatan suhu

Buka `exercises/20/homework/05-temperatures.c`. Baca suhu berupa bilangan
bulat, satu per baris, sampai baris kosong atau akhir input. Lewati baris
yang bukan angka dengan pesan `Skipped.`. Lalu cetak jumlah bacaan, yang
terendah, yang tertinggi, rata-rata dengan satu desimal, dan berapa yang
di bawah nol. Kalau tidak ada bacaan, cetak `No readings.` sebagai
gantinya. Untuk `4`, `-2`, `abc`, `9`, `-4`, `4`, dan satu baris kosong,
output-nya diakhiri dengan:

    5 readings
    lowest -4, highest 9
    average 2.2
    2 below zero
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](20-loop-patterns-solutions.html).
