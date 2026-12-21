# 38. Menangani error — Solusi PR

File solusi `.c` ada di `exercises/38/homework/solutions/`. Jalannya
di bawah ini sungguhan; `$ echo $?` menunjukkan exit status di tempat
yang penting.

## Soal 1 — Membaca dalam rentang, dengan pemeriksaan

**Soal.** Buat `read_in_range` hanya menerima baris yang seluruhnya
berupa satu bilangan bulat di dalam rentang.

**Cara berpikir.** Dua perubahan, dan yang kedua mudah terlewat:

- `sscanf(line, "%d", &number) == 1` menjadi
  `parse_int(line, &number)`. Pemeriksaan rentang tetap di belakang
  `&&`, jadi ia hanya melihat `number` kalau `parse_int` sudah
  menyimpan angka di sana.
- `parse_int` ingin seluruh teks berupa angka, dan `fgets` menyimpan
  `'\n'` di akhir baris. Tanpa `line[strcspn(line, "\n")] = '\0';`
  setiap baris gagal, bahkan `4`.

Spasi di depan tidak masalah (` 31` berhasil), karena `parse_int`
membolehkannya; `4.5` dan `7abc` gagal, karena ada sesuatu setelah
angkanya.

**Solusi yang dikerjakan.** Fungsi yang diubah:

```c
bool read_in_range(const char *prompt, int low, int high, int *result) {
    char line[50] = "";
    int number = 0;

    printf("%s", prompt);
    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return false;
        }
        line[strcspn(line, "\n")] = '\0';
        if (parse_int(line, &number) && number >= low && number <= high) {
            *result = number;
            return true;
        }
        printf("Enter a whole number from %d to %d: ", low, high);
    }
}
```

    Month (1 to 12): 7abc
    Enter a whole number from 1 to 12: 4.5
    Enter a whole number from 1 to 12: 13
    Enter a whole number from 1 to 12: 4
    Day (1 to 31):  31
    Month 4, day 31

**Kesalahan umum.**

- Lupa menghapus newline. Program lalu menolak setiap jawaban, dan
  loop-nya bertanya terus sampai Ctrl+D.
- Memeriksa rentang sebelum `parse_int`, atau dengan `||`. `number`
  berisi nilai benar yang terakhir (atau 0), dan baris yang salah bisa
  lolos pemeriksaan rentang dengan nilai itu.
- Menghapus pemeriksaan `NULL` pada `fgets`. Di akhir input, `line`
  menyimpan isi lamanya dan loop-nya tidak pernah berakhir (Bab 18).

## Soal 2 — Periksa setiap pemanggilan

**Soal.** Tambahkan pemeriksaan yang hilang ke program yang memberi
nomor pada baris-baris sebuah file.

**Cara berpikir.** Pertama daftar pemanggilan yang bisa gagal, dari
tabel di bab: dua `fopen`, `fgets` (akhir atau error: `ferror`),
`fprintf` ke output, `fclose` untuk output. `fclose` untuk file input
tidak bisa kehilangan data, jadi tidak perlu diperiksa.

Lalu pembersihannya. Ada dua file, dan kegagalan setelah `fopen`
pertama harus menutupnya. Itu situasi `exercises/38/06-cleanup.c`,
jadi pekerjaannya pindah ke fungsi dengan `goto cleanup`. `main` hanya
menyimpan pemeriksaan argumen dan exit status.

Starter-nya crash kalau file input tidak ada, karena `fgets` membaca
dari stream `NULL`:

```bash
./number-lines missing.txt numbered.txt
```

Output:

    Segmentation fault (core dumped)

**Solusi yang dikerjakan.**

```c
// Homework 38, problem 2 -- solution.
//
// The work moves into a function with one exit path, as in
// exercises/38/06-cleanup.c: both FILE pointers start as NULL, every
// failure jumps to cleanup, and cleanup closes only what was opened.
// The output file is closed with a check, because fclose writes what
// is still in the buffer; with /dev/full that is where the error shows.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Copies from into to with a line number in front of each line.
// Returns false after printing a message to stderr when a step fails.
bool number_lines(const char *from, const char *to) {
    bool ok = false;
    FILE *in = NULL;
    FILE *out = NULL;
    char line[100] = "";
    int number = 0;

    in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "number-lines: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        number++;
        if (fprintf(out, "%3d  %s", number, line) < 0) {
            fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
            goto cleanup;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "number-lines: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    if (out != NULL && fclose(out) == EOF) {
        fprintf(stderr, "number-lines: %s: %s\n", to, strerror(errno));
        ok = false;
    }
    if (in != NULL) {
        fclose(in);
    }
    return ok;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s FROM TO\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (!number_lines(argv[1], argv[2])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
./number-lines exercises/38/homework/scores.txt numbered.txt
echo $?
```

Output:

    0

```bash
head -3 numbered.txt
```

Output:

      1  78
      2  92
      3  

```bash
./number-lines missing.txt numbered.txt
```

Output:

    number-lines: missing.txt: No such file or directory

```bash
./number-lines exercises/38/homework/scores.txt no-dir/numbered.txt
```

Output:

    number-lines: no-dir/numbered.txt: No such file or directory

```bash
./number-lines exercises/38/homework/scores.txt /dev/full
```

Output:

    number-lines: /dev/full: No space left on device

```bash
echo $?
```

Output:

    1

Baris 3 di `scores.txt` kosong, jadi baris 3 output-nya hanya nomornya.

**Kesalahan umum.**

- Memeriksa `fopen` tapi return tanpa menutup file yang sudah terbuka.
  Setiap `return` lebih awal setelah `fopen` pertama butuh
  `fclose(in)`; dengan `goto cleanup` itu ada di satu tempat.
- Tidak memeriksa `fclose(out)`. Jalan dengan `/dev/full` lalu berakhir
  dengan status 0 tanpa pesan, dan `numbered.txt` akan tidak lengkap
  di disk yang penuh.
- Mencetak error dengan `perror("number-lines")`. Hasilnya
  `number-lines: No space left on device`, yang tidak mengatakan file
  yang mana. `fprintf` dengan `strerror(errno)` bisa menambahkan nama
  file-nya.
- Memakai `fclose(out)` di pembersihan tanpa memeriksa `out != NULL`.
  `fclose(NULL)` tidak boleh, tidak seperti `free(NULL)`.

## Soal 3 — Statistik nilai

**Soal.** Baca angka dari file ke list, laporkan baris salah yang
pertama beserta nomornya, cetak angka yang sudah diurutkan dan
rata-ratanya.

**Cara berpikir.** Rencanakan sumber dayanya dulu: file yang terbuka
dan memori list-nya. Keduanya dimulai kosong (`in = NULL`,
`list_init`), dan `cleanup` membebaskan keduanya. `list_free` pada list
kosong membebaskan `NULL`, yang tidak masalah, jadi pembersihannya
tidak perlu memeriksa list.

Lalu loop-nya:

1. Hitung barisnya, termasuk yang kosong, supaya nomornya cocok dengan
   nomor baris yang ditunjukkan editor.
2. Hapus `"\r\n"` (Bab 36); lewati baris kosong.
3. `parse_int`; kalau gagal, cetak `FILE:LINE:` dan teksnya di dalam
   kurung siku, lalu lompat ke `cleanup`. Kurung siku menunjukkan
   teksnya persis, termasuk spasi.
4. `list_append`; kalau gagal, lompat ke `cleanup` juga.

Setelah loop, `ferror` mengatakan apakah `fgets` berhenti di akhir
file atau karena error. File tanpa angka bukan error: ia mencetak
pesan dan menghindari pembagian dengan nol. Jumlahnya berupa
`long long`, supaya banyak nilai besar tidak membuatnya overflow.

**Solusi yang dikerjakan.** Fungsi barunya:

```c
// Prints the sorted scores in the file at path and their average.
// Returns false after printing a message to stderr when a step fails.
bool print_stats(const char *path) {
    bool ok = false;
    FILE *in = NULL;
    struct int_list scores;
    list_init(&scores);
    char line[100] = "";
    int line_number = 0;
    int score = 0;

    in = fopen(path, "r");
    if (in == NULL) {
        fprintf(stderr, "score-stats: %s: %s\n", path, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!parse_int(line, &score)) {
            fprintf(stderr, "score-stats: %s:%d: not a whole number: [%s]\n",
                    path, line_number, line);
            goto cleanup;
        }
        if (!list_append(&scores, score)) {
            fprintf(stderr, "score-stats: not enough memory\n");
            goto cleanup;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "score-stats: %s: %s\n", path, strerror(errno));
        goto cleanup;
    }

    if (scores.count == 0) {
        printf("No scores in %s.\n", path);
    } else {
        qsort(scores.data, scores.count, sizeof scores.data[0], compare_ints);
        long long sum = 0;
        printf("%zu scores:", scores.count);
        for (size_t i = 0; i < scores.count; i++) {
            printf(" %d", scores.data[i]);
            sum += scores.data[i];
        }
        printf("\n");
        printf("Average: %.2f\n", (double) sum / scores.count);
    }
    ok = true;

cleanup:
    list_free(&scores);
    if (in != NULL) {
        fclose(in);
    }
    return ok;
}
```

```bash
./score-stats exercises/38/homework/scores.txt
```

Output:

    5 scores: 65 71 78 88 92
    Average: 78.80

```bash
./score-stats exercises/38/homework/bad-scores.txt
```

Output:

    score-stats: exercises/38/homework/bad-scores.txt:4: not a whole number: [8O]

```bash
echo $?
```

Output:

    1

```bash
./score-stats missing.txt
```

Output:

    score-stats: missing.txt: No such file or directory

```bash
./score-stats empty.txt
```

Output:

    No scores in empty.txt.

`scores.txt` punya baris kosong dan baris ` 71` dengan spasi di
depannya; keduanya ditangani. Di `bad-scores.txt` baris keempat adalah
`8O`, dengan huruf O, salah ketik yang akan dibaca `atoi` sebagai 8.

**Kesalahan umum.**

- Mendeklarasikan `struct int_list scores;` setelah `goto` pertama.
  Lompatannya lalu melewati `list_init`-nya, dan `cleanup` membebaskan
  sampah apa pun yang ada di struct itu. Deklarasikan dan inisialisasi
  semuanya sebelum `goto` pertama.
- Mencetak nilai sebelum seluruh file dibaca. Baris 4 yang salah lalu
  muncul setelah tiga nilai tercetak, dan output-nya terlihat seperti
  hasil.
- Hanya menghitung baris yang tidak kosong. Pesannya lalu menunjuk ke
  baris file yang salah.

## Soal 4 — Assert atau pemeriksaan?

**Soal.** Cari tahu apa yang dilakukan `assert`-nya, dengan dan tanpa
`NDEBUG`, dan ubah yang seharusnya menjadi pemeriksaan.

**Cara berpikir.** Jalankan starter-nya dulu:

```bash
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    95 A
    71 C
    grades: exercises/38/homework/04-grades.c:82: main: Assertion `parse_int(line, &score)' failed.
    Aborted (core dumped)

Satu salah ketik di input, dan program berhenti dengan pesan tentang
kode sumbernya sendiri. Sekarang dengan `-DNDEBUG`:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -DNDEBUG -o grades exercises/38/homework/04-grades.c
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    0 F
    0 F
    0 F
    0 F
    0 F

Setiap baris memberi `0 F`. Dengan `NDEBUG`, seluruh `assert(...)`
dihapus, dan bersamanya pemanggilan `parse_int`. `score` tetap 0.
`assert` di `letter_grade` juga hilang, yang di sini tidak masalah.

Sekarang pisahkan keduanya dengan pertanyaan "bisakah ini terjadi
tanpa bug?":

- **Baris yang bukan nilai**: bisa, pengguna mana pun bisa mengetik
  `abc`. Itu error yang harus ditangani: sebuah `if`, sebuah pesan,
  lalu lanjut.
- **`letter_grade` dipanggil dengan 150**: hanya kalau `main` lupa
  memeriksa. Itu kesalahan di program, dan `assert`-nya tetap.

Jadi `main` memeriksa "apakah ini angka" dan "apakah dari 0 sampai
100" sebelum memanggil `letter_grade`. Sebuah `bool all_good` mengingat
bahwa ada baris yang salah, untuk exit status di akhir.

**Solusi yang dikerjakan.** `main` yang baru:

```c
int main(void) {
    char line[50] = "";
    int line_number = 0;
    bool all_good = true;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line_number++;
        line[strcspn(line, "\n")] = '\0';
        int score = 0;
        if (!parse_int(line, &score) || score < 0 || score > 100) {
            fprintf(stderr, "grades: line %d: not a score from 0 to 100: [%s]\n",
                    line_number, line);
            all_good = false;
            continue;
        }
        printf("%d %c\n", score, letter_grade(score));
    }

    if (!all_good) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    95 A
    71 C
    grades: line 3: not a score from 0 to 100: [abc]
    grades: line 4: not a score from 0 to 100: [150]
    58 F

```bash
echo $?
```

Output:

    1

Output-nya sama dengan dan tanpa `-DNDEBUG`.

**Kesalahan umum.**

- Membiarkan pemanggilan di dalam `assert` dan menambahkan `if`
  sesudahnya. Pemanggilannya tetap hilang dengan `NDEBUG`.
- Ikut menghapus `assert` dari `letter_grade`. Ia tidak ada biayanya,
  dan kalau perubahan `main` di kemudian hari lupa memeriksa rentang,
  ia langsung mengatakannya.
- Berhenti di baris salah yang pertama dengan `return EXIT_FAILURE`.
  Itu rancangan yang sah, tapi tugasnya meminta baris yang benar tetap
  dinilai.

## Tantangan — Kalkulator yang tidak bisa dikelabui

**Soal.** Kalkulator baris perintah di mana setiap kegagalan yang
mungkin mendapat pesannya sendiri.

**Cara berpikir.** Daftar kegagalannya sesuai urutan program
menemuinya, dan taruh setiap pemeriksaan sebelum langkah yang
membutuhkannya:

1. Jumlah argumen salah: pesan usage.
2. `argv[1]` atau `argv[3]` bukan bilangan bulat: `parse_int`.
3. `argv[2]` bukan salah satu dari empat operator. Harus tepat satu
   karakter, jadi `++` dan teks kosong juga gagal.
4. Pembagian dengan nol: diperiksa sebelum membagi (Bab 16).
5. Hasil yang tidak muat. Memeriksa overflow untuk setiap operasi
   secara terpisah itu rumit; menghitung di `long long` tidak. Jumlah,
   selisih atau hasil kali dua `int` selalu muat di `long long`, lalu
   satu pemeriksaan rentang mencakup semuanya, bahkan
   `-2147483648 / -1`, yang hasilnya 2147483648, satu lebih dari
   `INT_MAX`.

`x` dipakai karena shell mengganti `*` di baris perintah dengan nama
semua file di folder sebelum `calc` melihatnya.

**Solusi yang dikerjakan.**

```c
// Homework 38, challenge -- solution.
//
// Each check comes before the step that needs it: both numbers before
// any arithmetic, the operator before the switch, b before dividing.
// The result is computed in long long, where any sum, difference or
// product of two ints fits, and only then compared with INT_MIN and
// INT_MAX. That also catches INT_MIN / -1, the one division whose
// result does not fit in an int.

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Converts text to an int and stores it in *out. Returns false, and
// leaves *out unchanged, when text is not a whole number in base 10,
// has anything after the number, or does not fit in an int. Spaces
// before the number are allowed (strtol skips them); spaces after it
// are not.
bool parse_int(const char *text, int *out) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    if (end == text) {                  // no digits at all
        return false;
    }
    if (*end != '\0') {                 // something after the number
        return false;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;                   // too large for long, or for int
    }
    *out = (int) value;
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "usage: %s NUMBER OP NUMBER (OP is one of + - x /)\n", argv[0]);
        return EXIT_FAILURE;
    }

    int a = 0;
    if (!parse_int(argv[1], &a)) {
        fprintf(stderr, "calc: not a whole number: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    int b = 0;
    if (!parse_int(argv[3], &b)) {
        fprintf(stderr, "calc: not a whole number: %s\n", argv[3]);
        return EXIT_FAILURE;
    }

    const char *op = argv[2];
    if (strlen(op) != 1) {
        fprintf(stderr, "calc: unknown operator: %s\n", op);
        return EXIT_FAILURE;
    }

    long long result = 0;
    switch (op[0]) {
        case '+':
            result = (long long) a + b;
            break;
        case '-':
            result = (long long) a - b;
            break;
        case 'x':
            result = (long long) a * b;
            break;
        case '/':
            if (b == 0) {
                fprintf(stderr, "calc: division by zero\n");
                return EXIT_FAILURE;
            }
            result = (long long) a / b;
            break;
        default:
            fprintf(stderr, "calc: unknown operator: %s\n", op);
            return EXIT_FAILURE;
    }

    if (result < INT_MIN || result > INT_MAX) {
        fprintf(stderr, "calc: result does not fit in an int\n");
        return EXIT_FAILURE;
    }
    printf("%lld\n", result);
    return EXIT_SUCCESS;
}
```

```bash
./calc 12 + 30
```

Output:

    42

```bash
./calc 6 x 7
```

Output:

    42

```bash
./calc -7 / 2
```

Output:

    -3

```bash
./calc 12x + 1
```

Output:

    calc: not a whole number: 12x

```bash
./calc 12 % 5
```

Output:

    calc: unknown operator: %

```bash
./calc 12 ++ 1
```

Output:

    calc: unknown operator: ++

```bash
./calc 7 / 0
```

Output:

    calc: division by zero

```bash
./calc 2147483647 + 1
```

Output:

    calc: result does not fit in an int

```bash
./calc 100000 x 100000
```

Output:

    calc: result does not fit in an int

```bash
./calc -2147483648 / -1
```

Output:

    calc: result does not fit in an int

```bash
./calc 1 2
```

Output:

    usage: ./calc NUMBER OP NUMBER (OP is one of + - x /)

**Kesalahan umum.**

- `result = a + b;` tanpa cast. Kedua operand bertipe `int`, jadi
  penjumlahannya terjadi di `int` dan overflow sebelum nilainya sampai
  di `long long`. Satu operand harus dikonversi dulu:
  `(long long) a + b`.
- Membandingkan `a + b > INT_MAX` di `int`. Overflow `int` bertanda
  adalah undefined behaviour, jadi perbandingannya tidak berarti
  apa-apa.
- Memeriksa `op[0]` tanpa memeriksa panjangnya. `++` lalu dianggap
  sebagai `+`.

## Selesai?

Sekarang kamu bisa melaporkan kegagalan dari fungsi dan mengatakan
kegagalan yang mana, memeriksa setiap pemanggilan yang bisa gagal,
menulis pesan error yang mengatakan apa dan di mana, memberi program
exit status yang benar, membaca angka dengan `strtol` lewat
`parse_int`, membereskan dengan satu jalan keluar, dan memilih antara
`assert` dan penanganan error. Bab berikutnya,
[Testing kode C](39-testing.html), memeriksa fungsi seperti
`parse_int` secara otomatis, dengan program test kecil untuk setiap
modul.
