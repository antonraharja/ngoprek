# 37. Argumen baris perintah — Solusi PR

File solusi `.c` ada di `exercises/37/homework/solutions/`.

## Soal 1 — Jumlah

**Soal.** Jumlahkan bilangan bulat yang diberikan sebagai argumen.

**Cara berpikir.** Cek usage lebih dulu: dengan `argc < 2` tidak ada
yang dijumlahkan, dan program mengatakannya di `stderr`. Lalu satu
loop dari `argv[1]` sampai `argv[argc - 1]`, mengubah setiap argumen
dengan `parse_int` sebelum menjumlahkannya. Argumen salah yang pertama
mengakhiri program, jadi ia tidak pernah mencetak total yang diam-diam
melewatkan sesuatu. Totalnya `long long`: beberapa `int` besar bisa
berjumlah lebih dari yang muat di `int`.

**Solusi yang dikerjakan.**

```c
// Homework 37, problem 1 -- solution.
//
// The usage check comes first, so the loop only runs with at least one
// number. Each argument is converted before it is added; the first one
// that is not a whole number stops the program with a message naming
// it. The total is a long long, so many large ints do not overflow it.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
bool parse_int(const char *text, int *result) {
    int value = 0;
    char extra = '\0';
    if (sscanf(text, "%d %c", &value, &extra) != 1) {
        return false;
    }
    *result = value;
    return true;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s NUMBER...\n", argv[0]);
        return EXIT_FAILURE;
    }

    long long total = 0;
    for (int i = 1; i < argc; i++) {
        int number = 0;
        if (!parse_int(argv[i], &number)) {
            fprintf(stderr, "sum: not a whole number: %s\n", argv[i]);
            return EXIT_FAILURE;
        }
        total += number;
    }
    printf("%lld\n", total);
    return EXIT_SUCCESS;
}
```

```bash
./sum 3 4 5
```

Output:

    12

```bash
./sum 10 -2.5 x
```

Output:

    sum: not a whole number: -2.5

```bash
./sum; echo $?
```

Output:

    usage: ./sum NUMBER...
    1

```bash
./sum 2147483647 1
```

Output:

    2147483648

Yang dilaporkan `-2.5`, bukan `x`, karena program berhenti di argumen
salah yang pertama. Jalan terakhir menunjukkan kenapa totalnya
`long long`: 2147483647 adalah `int` terbesar.

**Kesalahan umum.**

- Memulai loop dari 0. `parse_int("./sum", ...)` gagal, dan setiap
  kali jalan program melaporkan namanya sendiri sebagai angka yang
  salah.
- Memakai `atoi`. `./sum 10 x` lalu mencetak 10, seolah `x` adalah 0.
- Mencetak usage dengan `printf`. Di terminal itu terlihat benar, tapi
  `./sum > total.txt` lalu menyembunyikan pesannya di dalam file.

## Soal 2 — Menghitung baris, kata dan byte

**Soal.** `wc` kecil untuk file dan untuk `stdin`.

**Cara berpikir.** Bagi pekerjaannya dua. `count_stream` menghitung
satu stream dan tidak tahu apa-apa tentang nama file; `main` memutuskan
stream mana yang dihitung, membuka dan menutupnya, mencetak dan
menjumlahkan. Menghitung baris dan byte adalah satu `if` dan satu `++`
per karakter. Kata butuh satu keadaan: apakah karakter sebelumnya ada
di dalam kata? Sebuah kata mulai di karakter bukan spasi yang
mengikuti spasi, atau yang merupakan karakter pertama. Ketiga
hitungannya berjalan bersama di sebuah struct, jadi fungsi bisa
mengembalikannya sebagai satu nilai, dan totalnya satu struct lagi.

**Solusi yang dikerjakan.**

```c
// Homework 37, problem 2 -- solution.
//
// count_stream reads one character at a time. Every character is a
// byte, every '\n' ends a line, and a word starts where a non-space
// character follows a space; in_word remembers which side of a word
// the previous character was on. Because the function takes a FILE *,
// main can give it stdin or an opened file. print_counts prints one
// line, with a name or without. Files that fail are skipped, and the
// status remembers that one failed.

#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct counts {
    long long lines;
    long long words;
    long long bytes;
};

// Counts the lines, words and bytes of in.
struct counts count_stream(FILE *in) {
    struct counts c = {0};
    bool in_word = false;
    int ch = fgetc(in);
    while (ch != EOF) {
        c.bytes++;
        if (ch == '\n') {
            c.lines++;
        }
        bool space = isspace(ch);
        if (!space && !in_word) {
            c.words++;
        }
        in_word = !space;
        ch = fgetc(in);
    }
    return c;
}

// Prints the three counts, then name when it is not NULL.
void print_counts(struct counts c, const char *name) {
    printf("%7lld %7lld %7lld", c.lines, c.words, c.bytes);
    if (name != NULL) {
        printf(" %s", name);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        print_counts(count_stream(stdin), NULL);
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    struct counts total = {0};
    for (int i = 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "wc: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        struct counts c = count_stream(in);
        fclose(in);
        print_counts(c, argv[i]);
        total.lines += c.lines;
        total.words += c.words;
        total.bytes += c.bytes;
    }
    if (argc > 2) {
        print_counts(total, "total");
    }
    return status;
}
```

```bash
./wc exercises/36/poem.txt exercises/36/stock.txt
```

Output:

          9      43     208 exercises/36/poem.txt
          6      10      91 exercises/36/stock.txt
         15      53     299 total

```bash
printf 'a b\nc\n' | ./wc
```

Output:

          2       3       6

```bash
./wc exercises/36/poem.txt nothing.txt; echo $?
```

Output:

          9      43     208 exercises/36/poem.txt
    wc: nothing.txt: No such file or directory
          9      43     208 total
    1

Angka-angkanya sama dengan `wc` asli di Ubuntu, yang mencetak tiga
hitungan yang sama dengan jarak lebih sempit. Baris kosong di puisi
hanya berisi `'\n'`, sebuah karakter spasi, jadi ia menambah satu
baris dan satu byte tapi tidak ada kata.

- **`struct counts` dikembalikan by value.** Ia berisi tiga angka
  biasa, kasus "struct kecil" dari Bab 32.
- **`print_counts(c, NULL)`** mencetak tanpa nama. `NULL` adalah cara
  biasa untuk mengatakan "tidak ada string".

**Kesalahan umum.**

- Menghitung kata di setiap spasi. Dua spasi berturut-turut, atau
  baris yang diawali spasi, lalu menambah kata yang tidak ada.
- Menghitung kata di `main` dan bukan di sebuah fungsi. Kode untuk
  `stdin` dan kode untuk file lalu harus ditulis dua kali.
- `return EXIT_FAILURE;` di file pertama yang tidak bisa dibuka.
  File-file lainnya lalu tidak dihitung. Ingat kegagalannya di
  `status` dan lanjutkan.

## Soal 3 — Mencari teks di file

**Soal.** Cetak setiap baris dari file-file yang disebut yang
mengandung sebuah teks, dengan pilihan mengabaikan huruf besar-kecil.

**Cara berpikir.** Argumennya dulu: `-i` opsional di `argv[1]`, lalu
`TEXT`, lalu paling sedikit satu file. `first` adalah indeks `TEXT`,
jadi "paling sedikit satu file sesudahnya" adalah
`argc - first >= 2`. Lalu satu fungsi mencari di satu stream yang
terbuka, dengan nama file hanya untuk dicetak. Untuk `-i`, bandingkan
salinan huruf kecil: `TEXT` dikecilkan sekali, sebelum loop; setiap
baris dikecilkan ke buffer kedua yang hanya dipakai untuk `strstr`,
jadi barisnya dicetak seperti di file.

**Solusi yang dikerjakan.**

```c
// Homework 37, problem 3 -- solution.
//
// The option, if there is one, must be argv[1]; first then says where
// TEXT is, and the files follow it. find_in_file searches one open
// file, so main only opens, reports and closes. For -i, TEXT is lowered
// once, before the loop, and each line is lowered into a second buffer
// that is only used for strstr; the original line is what gets printed.

#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Writes a lower-case copy of text into out, cut to fit size.
void lower_into(char *out, size_t size, const char *text) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < size) {
        out[i] = (char) tolower(text[i]);
        i++;
    }
    out[i] = '\0';
}

// Prints the lines of in that contain text, as name:number: line. With
// ignore_case, text must already be in lower case.
void find_in_file(FILE *in, const char *name, const char *text, bool ignore_case) {
    char line[200] = "";
    char lower[200] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        const char *haystack = line;
        if (ignore_case) {
            lower_into(lower, sizeof lower, line);
            haystack = lower;
        }
        if (strstr(haystack, text) != NULL) {
            printf("%s:%d: %s\n", name, number, line);
        }
    }
}

int main(int argc, char *argv[]) {
    bool ignore_case = false;
    int first = 1;      // index of TEXT
    if (argc > 1 && strcmp(argv[1], "-i") == 0) {
        ignore_case = true;
        first = 2;
    }
    if (argc - first < 2 || argv[first][0] == '-') {
        fprintf(stderr, "usage: %s [-i] TEXT FILE...\n", argv[0]);
        return EXIT_FAILURE;
    }

    char text[200] = "";
    if (ignore_case) {
        lower_into(text, sizeof text, argv[first]);
    } else {
        snprintf(text, sizeof text, "%s", argv[first]);
    }

    int status = EXIT_SUCCESS;
    for (int i = first + 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "find-text: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        find_in_file(in, argv[i], text, ignore_case);
        fclose(in);
    }
    return status;
}
```

```bash
./find-text -i RAIN exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    exercises/36/poem.txt:1: Rain on the tin roof,

```bash
./find-text small exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    exercises/36/poem.txt:5: small rivers down the glass.
    exercises/36/poem.txt:9: a small piece of the sky.

```bash
./find-text the; echo $?
```

Output:

    usage: ./find-text [-i] TEXT FILE...
    1

Bentuk output `NAME:NUMBER: LINE` adalah yang dicetak `grep -n` untuk
beberapa file.

**Kesalahan umum.**

- Mengecilkan baris di tempatnya lalu mencetaknya. Output-nya lalu
  menunjukkan `rain on the tin roof,` dan bukan baris di file.
- Hanya mengecilkan baris, tidak `TEXT`. `-i RAIN` lalu tidak pernah
  cocok, karena baris yang dikecilkan tidak punya huruf kapital.
- `argc < 3` sebagai satu-satunya pengecekan. `./find-text -i the`
  lolos: `the` dianggap `TEXT`, tidak ada file tersisa, dan program
  tidak mencari apa-apa lalu melaporkan berhasil.

## Soal 4 — Perbaiki shout

**Soal.** Empat kesalahan di program pendek yang memakai `argv`.

**Cara berpikir.** Jalankan dengan dua cara dulu. Dengan argumen,
AddressSanitizer melaporkan `SEGV` di `print_upper`, di alamat 0:
pembacaan lewat pointer `NULL`. Satu-satunya pointer yang diterima
`print_upper` adalah elemen `argv`, dan satu-satunya `NULL` di `argv`
adalah `argv[argc]`. Jadi loop-nya melangkah satu kali terlalu jauh:
`i <= argc`. Tanpa argumen, program crash dengan cara yang sama dan
bukannya mencetak usage, jadi pengecekan di atas loop tidak pernah
terpicu: `argc` tidak pernah di bawah 1. Dua kesalahan lainnya ada di
apa yang terjadi saat pengecekan itu terpicu.

**Solusi yang dikerjakan.**

```c
// Homework 37, problem 4 -- solution.
//
// The four mistakes:
// 1. argc < 1 is never true: argc counts the program's name, so it is
//    at least 1. "No words" is argc < 2.
// 2. The usage went to stdout with EXIT_SUCCESS. It is an error
//    message, so it goes to stderr, and the status is EXIT_FAILURE.
// 3. The loop started at 0, so the program's own name was printed.
//    The words start at argv[1].
// 4. The loop ran while i <= argc, so its last round read argv[argc],
//    which is NULL; print_upper then read through a NULL pointer, and
//    AddressSanitizer reported a SEGV. The words end at argv[argc - 1].
// With the loop starting at 1, the space goes before every word but
// the first: i > 1.

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

// Prints text in upper case, without a newline.
void print_upper(const char *text) {
    for (const char *p = text; *p != '\0'; p++) {
        putchar(toupper(*p));
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s WORD...\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        if (i > 1) {
            putchar(' ');
        }
        print_upper(argv[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
```

```bash
./shout hello "big world"
```

Output:

    HELLO BIG WORLD

```bash
./shout; echo $?
```

Output:

    usage: ./shout WORD...
    1

Keempat perubahan, dalam urutan yang ada di komentarnya:

| Tadinya | Sekarang | Kenapa |
|---|---|---|
| `argc < 1` | `argc < 2` | `argc` menghitung nama program |
| `printf(...)`, `EXIT_SUCCESS` | `fprintf(stderr, ...)`, `EXIT_FAILURE` | kesalahan usage adalah error |
| `int i = 0` | `int i = 1` | `argv[0]` adalah program, bukan kata |
| `i <= argc` | `i < argc` | `argv[argc]` adalah `NULL` |

**Kesalahan umum.**

- Hanya memperbaiki `i <= argc`. Crash-nya hilang, dan output-nya
  menjadi `./SHOUTHELLO BIG WORLD`, dengan nama program di dalamnya.
- Mengubah pengecekan spasi menjadi `i > 0` bersamaan dengan awal
  loop. Dengan loop mulai dari 1, itu menaruh spasi sebelum kata
  pertama.
- Membiarkan usage di `stdout`. Output-nya terlihat benar, tapi
  `./shout; echo $?` lalu mencetak 0, dan sebuah script tidak bisa
  tahu bahwa program gagal.

## Tantangan — Word frequency dengan argumen

**Soal.** Beri penghitung kata opsi `-n COUNT` dan nama file yang
opsional.

**Cara berpikir.** Kerjakan argumennya dalam dua langkah. Pertama urai
dan cek semuanya, tanpa membuka apa pun: `-n COUNT` opsional di
`argv[1]` dan `argv[2]`, lalu paling banyak satu argumen lagi. Baru
sesudah itu buka file-nya, kalau ada yang disebut. Urutan itu membuat
jalur error-nya pendek: kesalahan usage return sebelum ada yang perlu
ditutup atau dibebaskan.

`in` mulai sebagai `stdin` dan menjadi file yang dibuka kalau ada
nama, jadi `count_words` dipanggil sekali untuk kedua kasus. Sesudahnya,
tutup file-nya, tapi hanya kalau dibuka oleh program: `stdin` milik
siapa pun yang menjalankan program.

**Solusi yang dikerjakan.** Hanya `main` yang baru; sisanya dari
starter.

```c
int main(int argc, char *argv[]) {
    int top = 10;
    int first = 1;      // index of FILE, if there is one
    if (argc > 1 && strcmp(argv[1], "-n") == 0) {
        if (argc == 2 || !parse_int(argv[2], &top) || top < 1) {
            fprintf(stderr, "usage: %s [-n COUNT] [FILE]\n", argv[0]);
            return EXIT_FAILURE;
        }
        first = 3;
    }
    if (argc - first > 1 || (first < argc && argv[first][0] == '-')) {
        fprintf(stderr, "usage: %s [-n COUNT] [FILE]\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *in = stdin;
    if (first < argc) {
        in = fopen(argv[first], "r");
        if (in == NULL) {
            fprintf(stderr, "word-freq: %s: %s\n", argv[first], strerror(errno));
            return EXIT_FAILURE;
        }
    }

    struct word_list words;
    word_list_init(&words);
    int total = 0;
    bool counted = count_words(in, &words, &total);
    if (in != stdin) {
        fclose(in);
    }
    if (!counted) {
        fprintf(stderr, "Not enough memory.\n");
        word_list_free(&words);
        return EXIT_FAILURE;
    }

    print_report(&words, total, top);
    word_list_free(&words);
    return EXIT_SUCCESS;
}
```

Program lengkapnya ada di
`exercises/37/homework/solutions/05-word-freq.c`.

```bash
./word-freq -n 5 projects/05-word-frequency/sample.txt
```

Output:

    182 words, 105 different
     1. the          29
     2. and          9
     3. in           5
     4. river        5
     5. a            4

```bash
printf "The cat and the dog\n" | ./word-freq -n 2
```

Output:

    5 words, 4 different
     1. the          2
     2. and          1

```bash
./word-freq -n 3 nothing.txt; echo $?
```

Output:

    word-freq: nothing.txt: No such file or directory
    1

```bash
./word-freq -n 3 a b
```

Output:

    usage: ./word-freq [-n COUNT] [FILE]

Tanpa argumen, `./word-freq < projects/05-word-frequency/sample.txt`
mencetak 10 teratas yang sama dengan proyek 5. Di-compile dengan
`-g -fsanitize=address`, setiap jalan di atas berakhir tanpa laporan.

- **`argc - first > 1`** berarti lebih dari satu argumen sesudah
  opsi. `first < argc && argv[first][0] == '-'` menangkap opsi yang
  tidak dikenal seperti `-x`, yang kalau tidak akan dianggap nama file.
- **`counted` menyimpan hasil** `count_words` supaya file bisa ditutup
  sebelum hasilnya ditindaklanjuti, di kedua jalur.

**Kesalahan umum.**

- `fclose(stdin)` saat tidak ada file yang disebut. Di akhir program
  ini tidak ada ruginya, tapi fungsi yang menutup stream yang tidak ia
  buka merusak setiap pemanggil yang ingin lanjut membaca.
- Membuka file sebelum mengecek sisa argumennya. Kesalahan usage lalu
  harus menutupnya, dan pengecekan untuk setiap kesalahan berikutnya
  bertambah panjang.
- Mengabaikan hasil `parse_int` dan hanya mengecek `top < 1`.
  `parse_int` membiarkan `top` tetap 10 saat gagal, jadi `-n abc`
  jalan dengan nilai default dan bukannya dilaporkan.

## Selesai?

Sekarang kamu bisa membaca baris perintah lewat `argc` dan `argv`, tahu
bagaimana shell memecah dan mengutipnya, mencetak baris usage di
`stderr` dan berakhir dengan `EXIT_FAILURE`, mengecek angka dari
argumen, mengurai opsi sendiri, dan menulis alat yang menerima nama
file atau membaca `stdin`. Bab berikutnya,
[Menangani error](38-handling-errors.html), melihat error secara
keseluruhan: `strtol`, `errno` dan `ferror`, exit status, dan bagaimana
fungsi melaporkan kegagalan ke pemanggilnya.
