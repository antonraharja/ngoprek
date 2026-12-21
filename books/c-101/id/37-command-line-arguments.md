# 37. Argumen baris perintah

Program-program di Bab 36 punya nama file yang ditulis di dalam
kodenya. Untuk membaca file lain, kamu harus mengubah programnya dan
meng-compile-nya lagi. Alat-alat yang kamu pakai di terminal tidak
bekerja seperti itu. Kamu memberi tahu mereka apa yang harus dilakukan
saat menjalankannya:

    head -n 3 lines.txt
    gcc -std=c17 -Wall -o args exercises/37/01-args.c

Setiap kata sesudah nama program adalah **argumen baris perintah**
(command-line argument). Bab ini membahas:

1. `argc` dan `argv`: bagaimana `main` menerima argumen.
2. Bagaimana shell memecah baris perintah, dan tanda kutip.
3. Pesan usage, exit status, `EXIT_SUCCESS` dan `EXIT_FAILURE`.
4. Mengubah argumen menjadi angka.
5. Opsi seperti `-n 5` dan `--help`, diurai sendiri.
6. Nama file sebagai argumen: penghitung baris dan `head` kecil.

Contoh-contohnya ada di `exercises/37/`. Setiap contoh dijalankan
dengan argumen, seperti yang ditunjukkan baris `Run:` di header-nya.

## `argc` dan `argv`

`main` bisa menerima dua parameter. Ini `exercises/37/01-args.c`:

```c
// Chapter 37 example: the command-line arguments. argc counts them,
// including the program's own name; argv[0] is that name, argv[1] to
// argv[argc - 1] are the words typed after it, and argv[argc] is NULL.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o args exercises/37/01-args.c
// Run:     ./args hello "two words" 42

#include <stdio.h>

int main(int argc, char *argv[]) {
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    }
    if (argv[argc] == NULL) {
        printf("argv[%d] = NULL\n", argc);
    }
    return 0;
}
```

Dijalankan dengan tiga argumen:

```bash
./args hello "two words" 42
```

Output:

    argc = 4
    argv[0] = "./args"
    argv[1] = "hello"
    argv[2] = "two words"
    argv[3] = "42"
    argv[4] = NULL

Dan tanpa argumen:

```bash
./args
```

Output:

    argc = 1
    argv[0] = "./args"
    argv[1] = NULL

- **`int main(int argc, char *argv[])`** adalah bentuk kedua `main`
  yang diizinkan C. Nama-namanya konvensi: **arg**ument **c**ount dan
  **arg**ument **v**ector (kata lama untuk array). Tulis seperti ini;
  setiap programmer C langsung mengenalinya.
- **`argc`** menghitung string di `argv`, termasuk nama program itu
  sendiri, jadi nilainya paling sedikit 1. Argumen yang kamu ketik ada
  `argc - 1`.
- **`argv`** adalah array of pointer ke string. Sebagai parameter ia
  sebenarnya `char **argv` (Bab 27), dan kamu akan melihat kedua
  cara penulisannya. String-string itu milik program sampai ia
  selesai; kamu boleh membacanya dan mengirimnya ke mana-mana tanpa
  menyalin.
- **`argv[0]`** adalah nama program seperti yang diketik, di sini
  `./args`. Argumennya mulai di `argv[1]`, jadi loop atas argumen
  mulai dari 1.
- **`argv[argc]` adalah `NULL`**: satu pointer sesudah argumen
  terakhir, seperti `'\0'` sesudah sebuah string.
- **`42` adalah string**, `"42"`, seperti setiap argumen. Angka harus
  diubah, yang dibahas di bagian tersendiri di bawah.

Program yang tidak menerima argumen tetap memakai `int main(void)`.

## Bagaimana shell memecah baris

Shell, bukan programmu, yang memotong baris perintah menjadi argumen.
Spasi memisahkannya, dan tanda kutip menyatukan kata-kata:

```bash
./args "it's" '$HOME' "$HOME" exercises/36/*.txt
```

Output:

    argc = 6
    argv[0] = "./args"
    argv[1] = "it's"
    argv[2] = "$HOME"
    argv[3] = "/home/budi"
    argv[4] = "exercises/36/poem.txt"
    argv[5] = "exercises/36/stock.txt"
    argv[6] = NULL

- **Tanda kutipnya dibuang** sebelum program melihat argumennya.
  `"two words"` di atas tiba sebagai `two words`.
- **Kutip tunggal** menjaga semua isinya persis seperti diketik.
  **Kutip ganda** masih membiarkan shell mengganti `$HOME` dengan path
  folder home-mu. `'` di dalam kutip ganda adalah karakter biasa, jadi
  `"it's"` bisa.
- **`*` diuraikan oleh shell.** `exercises/36/*.txt` menjadi satu
  argumen untuk setiap file yang cocok, berurutan menurut abjad.
  Program tidak pernah melihat `*`-nya. Kalau dikutip, ia tetap apa
  adanya:

  ```bash
  ./args 'exercises/36/*.txt'
  ```

  Output:

      argc = 2
      argv[0] = "./args"
      argv[1] = "exercises/36/*.txt"
      argv[2] = NULL

Nama file yang mengandung spasi harus dikutip, kalau tidak ia tiba
sebagai dua argumen: `./count-lines "my notes.txt"`.

## Pesan usage dan exit status

Saat program dijalankan dengan cara yang salah, ia sebaiknya
mengatakan cara menjalankannya dan berakhir dengan status gagal. Ini
`exercises/37/02-greet.c`:

```c
// Chapter 37 example: a usage message and the exit status. Without
// names the program prints how to run it, on stderr, and ends with
// EXIT_FAILURE; otherwise it greets each name and ends with
// EXIT_SUCCESS. Check the status with echo $? after each run.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/37/02-greet.c
// Run:     ./greet Ana "Budi Santoso"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s NAME...\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        printf("Hello, %s!\n", argv[i]);
    }
    return EXIT_SUCCESS;
}
```

Dua kali jalan:

```bash
./greet Ana "Budi Santoso"
```

Output:

    Hello, Ana!
    Hello, Budi Santoso!

```bash
./greet
```

Output:

    usage: ./greet NAME...

- **Baris usage** mengikuti bentuk alat-alat lain: kata dalam huruf
  kapital mewakili sesuatu yang kamu isi, `...` berarti "satu atau
  lebih", dan `[ ]`, yang dipakai di bawah, berarti "opsional".
  `argv[0]` membuat barisnya menunjukkan nama yang dipakai untuk
  menjalankan program.
- **Ia pergi ke `stderr`**, seperti setiap pesan tentang masalah
  (Bab 36).
- **`EXIT_FAILURE`** dan **`EXIT_SUCCESS`**, dari `<stdlib.h>`, adalah
  nama standar untuk nilai yang dikembalikan `main`. Di Linux nilainya
  1 dan 0, dan `return 0;` berarti sama dengan `return EXIT_SUCCESS;`.
  Alat-alat di buku ini memakai nama-nama itu mulai sekarang, karena
  nama itu mengatakan arti angkanya.

Nilai yang dikembalikan `main` adalah **exit status** program. Bab 18
mengatakan bahwa nilai selain 0 memberi tahu siapa pun yang menjalankan
program bahwa program itu tidak menyelesaikan tugasnya. Di shell, `$?`
berisi status perintah terakhir:

```bash
./greet; echo $?
```

Output:

    usage: ./greet NAME...
    1

```bash
./greet Ana > /dev/null; echo $?
```

Output:

    0

`;` menjalankan dua perintah satu sesudah yang lain. `&&` menjalankan
yang kedua hanya kalau yang pertama berhasil, dan begitulah script
memakai status:

```bash
./greet Ana && echo "greet worked"
```

Output:

    Hello, Ana!
    greet worked

```bash
./greet && echo "greet worked"
```

Output:

    usage: ./greet NAME...

Bab 38 melanjutkan tentang exit status: nilai apa yang dipakai alat,
dan bagaimana program berakhir dengan nilai yang benar dari dalam
fungsi-fungsinya.

## Angka dari argumen

Argumen adalah teks, dan Bab 14 mengubah teks dengan `atoi`. Ini
`exercises/37/03-numbers.c`, yang membandingkan `atoi` dengan konversi
yang dicek:

```c
// Chapter 37 example: arguments are strings, so a number must be
// converted. atoi gives 0 for text that is not a number and stops
// quietly at the first character that does not fit. parse_int accepts
// only text that is a whole number from start to end, and says so.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o numbers exercises/37/03-numbers.c
// Run:     ./numbers 42 -7 abc 12abc 3.5 " 8 "

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
// (Numbers too large for an int are not caught; Chapter 38 does that.)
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
    for (int i = 1; i < argc; i++) {
        int number = 0;
        printf("%-8s atoi: %3d   parse_int: ", argv[i], atoi(argv[i]));
        if (parse_int(argv[i], &number)) {
            printf("%d\n", number);
        } else {
            printf("not a whole number\n");
        }
    }
    return 0;
}
```

```bash
./numbers 42 -7 abc 12abc 3.5 " 8 " ""
```

Output:

    42       atoi:  42   parse_int: 42
    -7       atoi:  -7   parse_int: -7
    abc      atoi:   0   parse_int: not a whole number
    12abc    atoi:  12   parse_int: not a whole number
    3.5      atoi:   3   parse_int: not a whole number
     8       atoi:   8   parse_int: 8
             atoi:   0   parse_int: not a whole number

- **`atoi`** tidak pernah protes. `abc` dan argumen kosong `""`
  memberi 0, sama seperti `0` sungguhan; `12abc` dan `3.5` memberi
  angka di awalnya. Untuk teks yang kamu ketik di programmu sendiri
  itu bisa diterima. Untuk argumen dari pengguna, `./repeat -n abc`
  diam-diam berarti `-n 0`.
- **`parse_int`** membaca dengan `sscanf(text, "%d %c", ...)`. `%d`
  membaca angkanya; `" %c"` lalu melewati spasi dan mencoba membaca
  satu karakter lagi. Untuk angka yang bersih tidak ada, dan `sscanf`
  mengembalikan 1. Untuk `12abc` ia membaca `a` dan mengembalikan 2;
  untuk `abc`, `%d` gagal dan ia mengembalikan 0. Spasi sebelum dan
  sesudah angka diperbolehkan.
- **`parse_int` mengembalikan `bool` dan menyerahkan angkanya lewat
  pointer**, pola dari Bab 26. `result` hanya berubah kalau berhasil,
  jadi pemanggil bisa mengisi nilai default lebih dulu.
- **Satu celah masih ada:** angka yang terlalu besar untuk `int`,
  seperti `99999999999`, tidak tertangkap: standar C tidak mengatakan
  apa yang dilakukan `sscanf` dengannya. Bab 38 mengganti isi
  `parse_int` dengan `strtol`, yang juga melaporkan itu.

`atoi` boleh di contoh; pakai `parse_int` untuk apa pun yang diketik
pengguna.

## Opsi

Banyak alat menerima **opsi**: argumen yang diawali `-` dan mengubah
cara kerja program. Sebagian berdiri sendiri, seperti `-u`; sebagian
mengambil argumen berikutnya sebagai nilainya, seperti `-n 3`. Ini
`exercises/37/04-repeat.c`:

```c
// Chapter 37 example: options parsed by hand. Arguments that start with
// '-' come first and are read one by one; "-n" takes the next argument
// as its value. The first argument that is not an option starts the
// words. --help prints the help on stdout and succeeds; a mistake
// prints a message and the usage line on stderr and fails.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o repeat exercises/37/04-repeat.c
// Run:     ./repeat -n 3 -u hello world

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void print_usage(FILE *out, const char *program) {
    fprintf(out, "usage: %s [-n COUNT] [-u] WORD...\n", program);
}

void print_help(const char *program) {
    print_usage(stdout, program);
    printf("Prints the words COUNT times (default 2).\n");
    printf("  -n COUNT  how many times, 1 to 100\n");
    printf("  -u        in upper case\n");
    printf("  --help    show this help\n");
}

// Prints text in upper case, without a newline.
void print_upper(const char *text) {
    for (const char *p = text; *p != '\0'; p++) {
        putchar(toupper(*p));
    }
}

int main(int argc, char *argv[]) {
    int count = 2;
    bool upper = false;

    int i = 1;
    while (i < argc && argv[i][0] == '-') {
        if (strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return EXIT_SUCCESS;
        } else if (strcmp(argv[i], "-u") == 0) {
            upper = true;
            i++;
        } else if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 == argc) {
                fprintf(stderr, "%s: -n needs a number\n", argv[0]);
                return EXIT_FAILURE;
            }
            if (!parse_int(argv[i + 1], &count) || count < 1 || count > 100) {
                fprintf(stderr, "%s: -n: not a number from 1 to 100: %s\n", argv[0], argv[i + 1]);
                return EXIT_FAILURE;
            }
            i += 2;
        } else {
            fprintf(stderr, "%s: unknown option: %s\n", argv[0], argv[i]);
            print_usage(stderr, argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (i == argc) {
        print_usage(stderr, argv[0]);
        return EXIT_FAILURE;
    }

    for (int round = 0; round < count; round++) {
        for (int w = i; w < argc; w++) {
            if (w > i) {
                putchar(' ');
            }
            if (upper) {
                print_upper(argv[w]);
            } else {
                fputs(argv[w], stdout);
            }
        }
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
```

Beberapa kali jalan:

```bash
./repeat hello
```

Output:

    hello
    hello

```bash
./repeat -n 3 -u hello world
```

Output:

    HELLO WORLD
    HELLO WORLD
    HELLO WORLD

```bash
./repeat --help
```

Output:

    usage: ./repeat [-n COUNT] [-u] WORD...
    Prints the words COUNT times (default 2).
      -n COUNT  how many times, 1 to 100
      -u        in upper case
      --help    show this help

```bash
./repeat -x hi; echo $?
```

Output:

    ./repeat: unknown option: -x
    usage: ./repeat [-n COUNT] [-u] WORD...
    1

```bash
./repeat -n abc hi
```

Output:

    ./repeat: -n: not a number from 1 to 100: abc

- **Loop-nya membaca opsi selama argumennya diawali `-`.**
  `argv[i][0]` adalah karakter pertama argumen `i`. Argumen pertama
  yang bukan opsi mengakhiri loop, dan `i` lalu adalah indeks kata
  pertama.
- **`i` maju 1 atau 2.** `-u` adalah satu argumen. `-n` juga mengambil
  argumen berikutnya, jadi ia lebih dulu mengecek bahwa argumen
  berikutnya ada (`i + 1 == argc` berarti `-n` ada di akhir), lalu
  mengubah dan mengecek rentangnya, lalu melewati keduanya dengan
  `i += 2`.
- **Nilai default diisi sebelum loop**: `count = 2` dan
  `upper = false` berlaku kecuali sebuah opsi mengubahnya.
- **`--help` adalah permintaan, bukan kesalahan.** Bantuannya pergi ke
  `stdout` dan statusnya berhasil, jadi `./repeat --help > help.txt`
  bisa. Kesalahan mendapat pesan dan baris usage pendek di `stderr`,
  dan gagal.
- **Setiap pesan error diawali nama program**, seperti yang dilakukan
  `cat: nothing.txt: No such file or directory`. Saat beberapa alat
  jalan dalam satu perintah, ini menunjukkan alat mana yang mengeluh.

Dua hal yang tidak dilakukan pengurai buatan sendiri ini. Kata yang
diawali `-`, seperti `-5`, dianggap opsi:

```bash
./repeat -n 2 -5 degrees
```

Output:

    ./repeat: unknown option: -5
    usage: ./repeat [-n COUNT] [-u] WORD...

Banyak alat menerima `--` dengan arti "tidak ada opsi lagi sesudah
ini", dan tidak bisa dibingungkan seperti itu; `./repeat` tidak. Dan
opsi harus datang sebelum kata-katanya.

POSIX, standar yang diikuti Linux dan sistem mirip Unix lainnya, punya
fungsi untuk pekerjaan ini: `getopt` di `<unistd.h>`. Ia menangani
`--`, opsi gabungan seperti `-un 3`, dan pesan error. Ia bukan bagian
dari C standar, jadi program yang memakainya tidak bisa di-compile
dengan setiap compiler C, dan buku ini mengurai sendiri. Kamu akan
bertemu `getopt` di kode orang lain, dan loop-nya mirip dengan yang di
atas.

::: try-this
Tambahkan opsi `-s SEPARATOR` ke `exercises/37/04-repeat.c` yang
menaruh `SEPARATOR` di antara kata-kata sebagai ganti spasi, supaya
`./repeat -s ", " -n 1 a b c` mencetak `a, b, c`. Tambahkan juga ke
bantuannya.
:::

## Nama file sebagai argumen

Dengan `argv`, file-file dari Bab 36 bisa datang dari baris perintah.
Ini `exercises/37/05-count-lines.c`:

```c
// Chapter 37 example: file names as arguments. count-lines counts the
// lines of each file named on the command line, or of stdin when no
// file is named. A file that cannot be opened is reported on stderr and
// skipped; the exit status says whether every file worked.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-lines exercises/37/05-count-lines.c
// Run:     ./count-lines exercises/36/poem.txt exercises/36/stock.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the number of lines in in. A last line without '\n' counts.
long long count_lines(FILE *in) {
    long long lines = 0;
    int previous = '\n';
    int c = fgetc(in);
    while (c != EOF) {
        if (c == '\n') {
            lines++;
        }
        previous = c;
        c = fgetc(in);
    }
    if (previous != '\n') {
        lines++;
    }
    return lines;
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("%lld\n", count_lines(stdin));
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    long long total = 0;
    for (int i = 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "count-lines: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        long long lines = count_lines(in);
        fclose(in);
        printf("%6lld %s\n", lines, argv[i]);
        total += lines;
    }
    if (argc > 2) {
        printf("%6lld total\n", total);
    }
    return status;
}
```

Beberapa kali jalan:

```bash
./count-lines exercises/36/poem.txt exercises/36/stock.txt
```

Output:

         9 exercises/36/poem.txt
         6 exercises/36/stock.txt
        15 total

```bash
./count-lines exercises/36/poem.txt nothing.txt; echo $?
```

Output:

         9 exercises/36/poem.txt
    count-lines: nothing.txt: No such file or directory
         9 total
    1

```bash
./count-lines < exercises/36/poem.txt
```

Output:

    9

```bash
printf 'one\ntwo\nthree' | ./count-lines
```

Output:

    3

- **Tanpa nama file berarti `stdin`.** `count_lines` menerima
  `FILE *`, jadi ia menghitung file yang dibuka atau `stdin` dengan
  cara yang sama. Program bekerja dengan `<` dan di pipe, seperti
  yang disarankan Bab 36 untuk alat.
- **File yang tidak bisa dibuka tidak menghentikan yang lain.** Pesannya
  menyebut alatnya, file-nya dan alasannya, dalam bentuk yang dipakai
  alat-alat lain, dengan `strerror(errno)` dari Bab 36. `status`
  mengingat bahwa ada yang gagal, dan `main` mengembalikannya di akhir.
- **Setiap file ditutup segera sesudah dihitung.** Dengan
  `./count-lines exercises/*/*.c`, ratusan file disebut; hanya satu
  yang terbuka pada satu waktu.
- **Baris terakhir tanpa `'\n'` ikut dihitung.**
  `printf 'one\ntwo\nthree'` berakhir tanpa `'\n'`, dan `previous`
  mengingat apakah karakter terakhir adalah `'\n'`. Untuk file kosong,
  `previous` tetap bernilai awalnya, `'\n'`, dan hitungannya tetap 0.

Di Linux, `fopen` bisa membuka folder untuk dibaca; `fgetc` pertama
lalu gagal. `./count-lines exercises` melaporkan 0 baris dan berhasil.
Membedakan akhir file dari pembacaan yang gagal butuh `ferror`, di
Bab 38.

Alat kedua mencetak baris-baris pertama file, seperti perintah `head`
yang dipakai di Bab 36. Ini `exercises/37/06-head.c`:

```c
// Chapter 37 example: a small version of the head tool. It prints the
// first lines of each file, or of stdin when no file is named. -n sets
// how many lines (10 when it is not given). With more than one file,
// each one gets a header line.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o head exercises/37/06-head.c
// Run:     ./head -n 3 exercises/36/poem.txt exercises/36/stock.txt

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// Copies the first count lines of in to stdout.
void print_head(FILE *in, int count) {
    int lines = 0;
    while (lines < count) {
        int c = fgetc(in);
        if (c == EOF) {
            break;
        }
        putchar(c);
        if (c == '\n') {
            lines++;
        }
    }
}

int main(int argc, char *argv[]) {
    int count = 10;
    int first = 1;      // index of the first file name

    if (argc > 1 && strcmp(argv[1], "-n") == 0) {
        if (argc == 2 || !parse_int(argv[2], &count) || count < 0) {
            fprintf(stderr, "usage: %s [-n COUNT] [FILE...]\n", argv[0]);
            return EXIT_FAILURE;
        }
        first = 3;
    }

    if (first == argc) {
        print_head(stdin, count);
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    bool several = argc - first > 1;
    for (int i = first; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "head: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        if (several) {
            if (i > first) {
                putchar('\n');
            }
            printf("==> %s <==\n", argv[i]);
        }
        print_head(in, count);
        fclose(in);
    }
    return status;
}
```

Beberapa kali jalan:

```bash
./head -n 3 exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    ==> exercises/36/poem.txt <==
    Rain on the tin roof,
    a kettle starts to sing,
    the cat goes to the window

    ==> exercises/36/stock.txt <==
    rice|12|1.25
    cooking oil|4|2.80
    eggs (box of 10)|7|1.90

```bash
./head -n 2 < exercises/36/stock.txt
```

Output:

    rice|12|1.25
    cooking oil|4|2.80

```bash
./head -n x; echo $?
```

Output:

    usage: ./head [-n COUNT] [FILE...]
    1

- **`-n` hanya dicari di `argv[1]`**, yang membuat penguraiannya cukup
  satu `if`. `first` adalah indeks nama file pertama: 1 tanpa `-n`, 3
  dengan `-n`.
- **`print_head` menyalin karakter**, bukan baris, dan menghitung
  `'\n'`-nya, jadi panjang baris tidak penting dan tidak perlu buffer.
- **Baris header** hanya muncul kalau lebih dari satu file disebut,
  seperti di `head` yang asli. `several` dihitung sekali, sebelum
  loop.
- **`-n 0`** diperbolehkan dan tidak mencetak apa-apa, sama seperti
  `head` yang asli.

::: try-this
Jalankan `./head -n 1 exercises/*/homework/solutions/01-*.c` untuk
melihat baris pertama setiap solusi pertama di buku ini sejauh ini.
Lalu kirim output satu alat ke alat lain dengan pipe:
`./count-lines exercises/*/*.c | ./head -n 5`.
:::

## Kembali ke Word Frequency

Proyek 5 berakhir dengan "mengambil nama file atau angka 10 dari command
line (Bab 37)". Semua yang dibutuhkan untuk itu sekarang sudah
ada:

- `main` menjadi `int main(int argc, char *argv[])`, dengan opsi
  `-n COUNT` sebagai ganti `TOP_COUNT`, dicek dengan `parse_int`.
- Argumen `FILE` yang opsional dibuka dengan `fopen`; tanpanya,
  program membaca `stdin`, jadi `<` tetap bisa dipakai.
- `read_line` menerima `FILE *`, perubahan dari tantangan Bab 36.
- Kata dan hitungannya adalah satu struct, diurutkan dengan `qsort`,
  seperti di tantangan Bab 32.

Tantangan bab ini menyatukannya:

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

## PR

File PR ada di `exercises/37/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Jalankan dari `~/c-work` dengan argumen,
seperti yang ditunjukkan baris `Run:` di setiap file, dan cek exit
status-nya dengan `echo $?`.

::: homework
### Soal 1 — Jumlah

Buka `exercises/37/homework/01-sum.c`. Jumlahkan bilangan bulat yang
diberikan sebagai argumen. Baris usage kalau tidak ada argumen, dan
pesan yang menyebut argumen yang salah:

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

### Soal 2 — Menghitung baris, kata dan byte

Buka `exercises/37/homework/02-wc.c`. Tulis `wc` kecil: baris, kata dan
byte untuk setiap file, total untuk beberapa file, dan `stdin` kalau
tidak ada file:

```bash
./wc exercises/36/poem.txt exercises/36/stock.txt
```

Output:

          9      43     208 exercises/36/poem.txt
          6      10      91 exercises/36/stock.txt
         15      53     299 total

### Soal 3 — Mencari teks di file

Buka `exercises/37/homework/03-find-text.c`. Tulis
`find-text [-i] TEXT FILE...`, yang mencetak setiap baris yang
mengandung `TEXT` sebagai `NAME:NUMBER: LINE`. `-i` mengabaikan huruf
besar dan kecil:

```bash
./find-text -i RAIN exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    exercises/36/poem.txt:1: Rain on the tin roof,

### Soal 4 — Perbaiki shout

Buka `exercises/37/homework/04-fix-shout.c`. Ia di-compile tanpa
warning, tapi punya empat kesalahan: satu membuatnya crash, satu ada
di pengecekan yang tidak pernah terpicu, dan dua ada di mana dan
bagaimana ia melaporkan penggunaan yang salah. Perbaiki supaya ia
mencetak:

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

### Tantangan — Word frequency dengan argumen

Buka `exercises/37/homework/05-word-freq.c`. Penghitungannya sudah
selesai; ubah `main` supaya menerima `[-n COUNT] [FILE]`, dengan baris
usage untuk argumen yang salah dan pesan untuk file yang tidak bisa
dibuka. Bebaskan semuanya di setiap jalan keluar, dan periksa dengan
AddressSanitizer.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](37-command-line-arguments-solutions.html).
