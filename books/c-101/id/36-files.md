# 36. File

Setiap program sejauh ini kehilangan datanya saat ia selesai. Input
datang dari keyboard atau, di proyek 5, dari file yang dikirim dengan
`<`; output pergi ke layar. **File** menyimpan data di antara
jalannya program: program bisa menyimpan daftar hari ini dan
memuatnya lagi besok, dan ia bisa membaca teks yang ditulis program
lain atau sebuah editor.

Bab ini memulai Bagian 8, tentang menulis alat baris perintah, dan
membahas:

1. Stream dan tipe `FILE *`.
2. Membuka file dengan `fopen`, menulis dengan `fprintf`, menutup
   dengan `fclose`.
3. Apa yang dilakukan saat `fopen` gagal: `NULL`, `errno`, `perror`,
   dan pesan error di `stderr`.
4. Membaca file baris per baris, dan baris yang berakhir dengan
   `"\r\n"`.
5. Kenapa menutup file penting: output yang di-buffer.
6. Mode `"r"`, `"w"` dan `"a"`.
7. Di mana program mencari file, dan `<`, `>` dibandingkan dengan
   `fopen`.
8. Membaca seluruh file ke memori.
9. Record: menyimpan dan memuat array of struct.

Contoh-contohnya ada di `exercises/36/`.

## Stream dan `FILE *`

Kamu sudah memakai tiga file sejak awal tanpa membukanya. `stdin`,
`stdout` dan `stderr` adalah **stream**: nilai bertipe `FILE *` yang
disiapkan `<stdio.h>` sebelum `main` mulai. `fgets(line, sizeof line,
stdin)` di Bab 15 sudah menyebut stream-nya. `FILE` adalah tipe struct
yang ditemukan Bab 33 di balik sebuah typedef. Ia adalah tipe opaque
dari Bab 35: program tidak pernah melihat isinya dan hanya mengirim
pointer-nya ke fungsi-fungsi library.

File di disk bekerja dengan cara yang sama: `fopen` memberimu
`FILE *` untuknya, fungsi-fungsi yang sudah kamu kenal membaca atau
menulis lewat pointer itu, dan `fclose` mengakhiri pekerjaannya:
constructor dan destructor dari Bab 35.
Sebagian besar fungsi itu punya bentuk yang menerima stream sebagai
parameter:

| Keyboard dan layar | Stream apa pun |
|---|---|
| `printf(format, ...)` | `fprintf(stream, format, ...)` |
| `puts(text)` (menambah `'\n'`) | `fputs(text, stream)` (tidak menambah apa-apa) |
| `putchar(c)` | `fputc(c, stream)` |
| `getchar()` | `fgetc(stream)` |
| `fgets(line, size, stdin)` | `fgets(line, size, stream)` |

`printf(...)` adalah `fprintf(stdout, ...)`, dan `getchar()` adalah
`fgetc(stdin)`.

## Menulis file

Ini `exercises/36/01-write-file.c`:

```c
// Chapter 36 example: write a file. fopen with "w" creates the file, or
// empties it when it already exists; fputs and fprintf write to it the
// way puts and printf write to the screen; fclose finishes the file.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o write-file exercises/36/01-write-file.c
// Run:     ./write-file

#include <stdio.h>

int main(void) {
    const char *names[3] = {"Ana", "Budi", "Keiko"};
    const int scores[3] = {82, 75, 91};

    FILE *out = fopen("scores.txt", "w");
    if (out == NULL) {
        perror("scores.txt");
        return 1;
    }

    fputs("Name   Score\n", out);
    for (size_t i = 0; i < 3; i++) {
        fprintf(out, "%-6s %5d\n", names[i], scores[i]);
    }

    if (fclose(out) == EOF) {
        perror("scores.txt");
        return 1;
    }
    printf("Wrote 3 scores to scores.txt.\n");
    return 0;
}
```

Output:

    Wrote 3 scores to scores.txt.

Nilai-nilainya tidak ada di layar. Mereka ada di file baru,
`scores.txt`, di folder tempat kamu menjalankan program:

```bash
cat scores.txt
```

Output:

    Name   Score
    Ana       82
    Budi      75
    Keiko     91

- **`FILE *out = fopen("scores.txt", "w");`** membuka file yang
  dinamai string pertama, dengan **mode** yang diberikan string kedua.
  `"w"` untuk menulis: file dibuat kalau belum ada, dan
  **dikosongkan** kalau sudah ada. Jalankan programnya dua kali dan
  `scores.txt` tetap berisi satu tabel, bukan dua.
- **`if (out == NULL)`**: `fopen` mengembalikan `NULL` kalau ia tidak
  bisa membuka file. Bagian berikutnya membahas pengecekan ini; setiap
  `fopen` di buku ini punya satu.
- **`fputs("Name   Score\n", out);`** menulis sebuah string. Berbeda
  dengan `puts`, ia tidak menambah `'\n'`, jadi string-nya membawa
  `'\n'` sendiri.
- **`fprintf(out, "%-6s %5d\n", ...)`** adalah `printf` dengan stream
  di depan. Setiap format dari Bab 9 bekerja sama.
- **`fclose(out)`** menyelesaikan file dan mengembalikan `FILE`-nya ke
  library. Sesudahnya, `out` tidak boleh dipakai. `fclose`
  mengembalikan `EOF` kalau tulisan terakhir gagal, misalnya karena
  disk penuh; untuk file yang kamu tulis, cek hasilnya. Bagian tentang
  buffer di bawah menunjukkan kenapa tulisan terakhir terjadi saat
  `fclose`.

## Saat `fopen` gagal

`fopen` gagal karena banyak alasan: file tidak ada, folder tidak ada,
kamu tidak punya izin. Ini `exercises/36/02-open-error.c`:

```c
// Chapter 36 example: what fopen does when it cannot open a file. It
// returns NULL and stores an error number in errno; strerror turns the
// number into text, and perror prints that text to stderr after a
// prefix of your choice.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o open-error exercises/36/02-open-error.c
// Run:     ./open-error

#include <errno.h>
#include <stdio.h>
#include <string.h>

// Tries to open path with mode and reports what happened. A file that
// opens is closed again at once.
void try_open(const char *path, const char *mode) {
    FILE *f = fopen(path, mode);
    if (f == NULL) {
        int error = errno;      // save it: the next call may change errno
        fprintf(stderr, "fopen(\"%s\", \"%s\"): errno %d, %s\n",
                path, mode, error, strerror(error));
        return;
    }
    printf("fopen(\"%s\", \"%s\"): opened\n", path, mode);
    fclose(f);
}

int main(void) {
    try_open("exercises/36/poem.txt", "r");
    try_open("missing.txt", "r");
    try_open("no-such-folder/notes.txt", "w");
    try_open("/etc/shadow", "r");

    FILE *in = fopen("missing.txt", "r");
    if (in == NULL) {
        perror("missing.txt");
        return 1;
    }
    fclose(in);
    return 0;
}
```

Output:

    fopen("exercises/36/poem.txt", "r"): opened
    fopen("missing.txt", "r"): errno 2, No such file or directory
    fopen("no-such-folder/notes.txt", "w"): errno 2, No such file or directory
    fopen("/etc/shadow", "r"): errno 13, Permission denied
    missing.txt: No such file or directory

- **`errno`**, dari `<errno.h>`, adalah sebuah `int` yang diisi
  fungsi-fungsi library saat mereka gagal. Setiap angka adalah satu
  alasan; `<errno.h>` memberinya nama, seperti `ENOENT` (2, "no such
  entry") dan `EACCES` (13, izin ditolak). `"w"` membuat file, tapi
  tidak membuat folder di atasnya, jadi `no-such-folder/notes.txt`
  gagal dengan `ENOENT` yang sama. `/etc/shadow` ada, tapi hanya
  administrator sistem yang boleh membacanya.
- **`errno` hanya bermakna tepat sesudah sebuah kegagalan.** Pemanggilan
  yang berhasil pun bisa mengubahnya, jadi `try_open` menyalinnya ke
  `error` sebelum memanggil apa pun.
- **`strerror(error)`**, dari `<string.h>`, mengembalikan teks untuk
  sebuah nomor error.
- **`perror("missing.txt")`** mencetak argumennya, `": "`, dan teks
  untuk `errno` saat itu, di **`stderr`**. Ini cara singkatnya, dan
  pola yang dipakai buku ini mulai sekarang adalah:

  ```c
  FILE *in = fopen(path, "r");
  if (in == NULL) {
      perror(path);
      return 1;
  }
  ```

  Path adalah awalan terbaik: pesannya lalu mengatakan file mana yang
  gagal dan kenapa. Program berakhir dengan 1, status "tidak berhasil"
  dari Bab 18.

Tanpa pengecekan itu, program jalan terus dengan stream `NULL`, dan
`fgets` pertama padanya crash:

    Segmentation fault (core dumped)

Bab 38 membahas error secara umum: lebih banyak tentang `errno`, dan
bagaimana sebuah fungsi melaporkan kegagalan ke pemanggilnya.

### `stdout` dan `stderr`

`stderr`, **standard error**, adalah stream ketiga. Hasil pergi ke
`stdout`; pesan tentang masalah pergi ke `stderr`, dengan
`fprintf(stderr, ...)` atau `perror`. Di terminal keduanya muncul di
jendela yang sama, jadi terlihat mirip. Bedanya terlihat saat output
dikirim ke tempat lain. `>` mengirim `stdout` ke sebuah file, dan
`stderr` tetap sampai ke layar:

```bash
./open-error > /dev/null
```

Output:

    fopen("missing.txt", "r"): errno 2, No such file or directory
    fopen("no-such-folder/notes.txt", "w"): errno 2, No such file or directory
    fopen("/etc/shadow", "r"): errno 13, Permission denied
    missing.txt: No such file or directory

`/dev/null` adalah file yang membuang semua yang ditulis ke sana, jadi
satu baris di `stdout` hilang. `2>` justru mengirim `stderr` ke file:

```bash
./open-error 2> errors.txt
```

Output:

    fopen("exercises/36/poem.txt", "r"): opened

Saat seseorang menyimpan hasil program dengan `>`, pesan error yang
pergi ke `stdout` akan ikut masuk ke hasilnya, tanpa terlihat. Jadi
mulai bab ini, pesan error pergi ke `stderr`;
`puts("Not enough memory.")` dari bab-bab sebelumnya menjadi
`fprintf(stderr, "Not enough memory.\n")`.

## Membaca file baris per baris

Bab 18 membaca baris dari keyboard sampai input berakhir dan
mengatakan bahwa file dibaca dengan loop yang sama. Ini
`exercises/36/03-read-lines.c`, yang membaca `exercises/36/poem.txt`:

```c
// Chapter 36 example: read a file line by line. The loop is the one of
// Chapter 18; only the stream changes, from stdin to the opened file.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-lines exercises/36/03-read-lines.c
// Run:     ./read-lines

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *path = "exercises/36/poem.txt";
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return 1;
    }

    char line[100] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        number++;
        printf("%2d: %s\n", number, line);
    }

    fclose(in);
    printf("%d lines\n", number);
    return 0;
}
```

Output:

     1: Rain on the tin roof,
     2: a kettle starts to sing,
     3: the cat goes to the window
     4: to watch the water bring
     5: small rivers down the glass.
     6: 
     7: By noon the street is dry,
     8: and only the puddles keep
     9: a small piece of the sky.
    9 lines

- **`fopen(path, "r")`** membuka untuk dibaca. File-nya harus ada.
- **Loop-nya loop Bab 18**, dengan `in` di tempat `stdin`. File punya
  akhir yang nyata, jadi `fgets` mengembalikan `NULL` sesudah baris
  terakhir tanpa ada yang menekan Ctrl+D. Baris 6 kosong: `fgets`
  hanya membaca `"\n"`, dan program mencetak teks kosong.
- **Baris yang lebih panjang dari buffer** datang dalam beberapa
  potong, seperti di Bab 18: `fgets` berhenti saat `line` penuh, dan
  pemanggilan berikutnya melanjutkan baris yang sama. Untuk baris
  sepanjang apa pun, `read_line` dari Bab 29 bisa membaca dari file
  juga; tantangan bab ini mengubahnya.
- **`fgets` mengembalikan `NULL` di akhir file dan juga saat membaca
  gagal**, yang jarang terjadi untuk file di disk. `ferror(in)`
  membedakan keduanya; Bab 38 memakainya.
- **`fclose(in)`** juga untuk file yang hanya dibaca. Sebuah program
  hanya bisa membuka file dalam jumlah terbatas pada saat yang sama
  (`ulimit -n` di terminal menunjukkan batasnya), dan program yang
  berjalan lama tanpa pernah menutup file akan kehabisan.

::: try-this
Ubah `path` di `exercises/36/03-read-lines.c` menjadi
`"exercises/36/01-write-file.c"`, supaya program mencetak source
code-nya sendiri dengan nomor baris. Lalu ubah `line[100]` menjadi
`line[10]` dan lihat bagaimana baris yang panjang datang dalam
beberapa potong.
:::

## Baris dari editor Windows

Linux mengakhiri setiap baris file teks dengan satu karakter, `'\n'`.
Windows mengakhirinya dengan dua, `'\r'` dan `'\n'`, ditulis `"\r\n"`
("carriage return, line feed", dari mesin ketik). File yang dibuat
dengan program Windows lalu disalin ke `~/c-work`, atau disimpan oleh
editor yang diatur ke akhir baris Windows, punya `'\r'` sebelum setiap
`'\n'`, dan cara membuang newline dari Bab 15 hanya membuang `'\n'`.
Ini `exercises/36/04-crlf.c`:

```c
// Chapter 36 example: a file with Windows line endings. Each line ends
// with "\r\n", so stripping only '\n' leaves a '\r' at the end of the
// line, and the line no longer equals "Ana". strcspn with "\r\n" stops
// at whichever of the two comes first.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o crlf exercises/36/04-crlf.c
// Run:     ./crlf

#include <stdio.h>
#include <string.h>

// Reads the first line of path and strips it at the first character
// from strip. Prints its length, its last character and whether it
// equals "Ana".
void check_first_line(const char *path, const char *strip, const char *label) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return;
    }
    char line[50] = "";
    if (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, strip)] = '\0';
        size_t length = strlen(line);
        printf("%s length %zu, last character code %d, equals \"Ana\": %d\n",
               label, length, line[length - 1], strcmp(line, "Ana") == 0);
    }
    fclose(in);
}

int main(void) {
    FILE *out = fopen("crlf.txt", "w");
    if (out == NULL) {
        perror("crlf.txt");
        return 1;
    }
    fputs("Ana\r\nBudi\r\n", out);      // what a Windows editor may save
    fclose(out);

    check_first_line("crlf.txt", "\n", "strip \"\\n\":  ");
    check_first_line("crlf.txt", "\r\n", "strip \"\\r\\n\":");
    return 0;
}
```

Output:

    strip "\n":   length 4, last character code 13, equals "Ana": 0
    strip "\r\n": length 3, last character code 97, equals "Ana": 1

Dengan hanya `'\n'` yang dibuang, barisnya adalah `"Ana\r"`: empat
karakter, yang terakhir berkode 13. Ia tercetak seperti `Ana`, karena
`'\r'` memindahkan kursor kembali ke awal baris, tapi `strcmp` melihat
bedanya, dan pencarian `Ana` gagal tanpa alasan yang terlihat. `cat -A`
menunjukkan karakter yang tersembunyi: `^M` adalah `'\r'`, dan `$`
menandai akhir baris.

```bash
cat -A crlf.txt
```

Output:

    Ana^M$
    Budi^M$

**`line[strcspn(line, "\r\n")] = '\0';`** memperbaikinya. `strcspn`
mengembalikan posisi karakter pertama yang ada di string keduanya,
jadi ia berhenti di `'\r'` kalau ada dan di `'\n'` kalau tidak. Untuk
baris dari Linux, hasilnya persis sama dengan cara yang lama. Mulai
sekarang, buku ini membuang akhir baris dengan `"\r\n"`.

VS Code menunjukkan `LF` atau `CRLF` di kanan status bar-nya untuk file
yang terbuka; klik untuk mengubah akhir baris file itu.

## Kenapa `fclose` penting: buffer

Menulis ke disk lambat dibandingkan menulis ke memori, jadi `fprintf`
tidak langsung ke disk setiap kali. Struct `FILE` punya **buffer**,
blok beberapa ribu byte, dan tulisan dikumpulkan di sana; library
mengirimnya ke file saat buffer penuh, saat kamu memanggil
**`fflush(stream)`**, atau saat `fclose`. Ini
`exercises/36/05-buffer.c`, yang melihat file dari luar selama ia
menulis:

```c
// Chapter 36 example: output to a file waits in a buffer in memory and
// reaches the file in larger pieces. fflush sends what is waiting;
// fclose sends it and closes the file. count_bytes opens the file a
// second time to see what is really in it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o buffer exercises/36/05-buffer.c
// Run:     ./buffer

#include <stdio.h>

// Returns the number of bytes in the file, or -1 if it cannot be opened.
long long count_bytes(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return -1;
    }
    long long count = 0;
    while (fgetc(in) != EOF) {
        count++;
    }
    fclose(in);
    return count;
}

int main(void) {
    const char *path = "buffer.txt";
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return 1;
    }

    fprintf(out, "First line.\n");
    printf("After fprintf: %lld bytes in the file\n", count_bytes(path));

    fflush(out);
    printf("After fflush:  %lld bytes in the file\n", count_bytes(path));

    fprintf(out, "Second line.\n");
    printf("After fprintf: %lld bytes in the file\n", count_bytes(path));

    fclose(out);
    printf("After fclose:  %lld bytes in the file\n", count_bytes(path));
    return 0;
}
```

Output:

    After fprintf: 0 bytes in the file
    After fflush:  12 bytes in the file
    After fprintf: 12 bytes in the file
    After fclose:  25 bytes in the file

Sesudah `fprintf` pertama, file-nya masih kosong: 12 byte dari
`"First line.\n"` ada di buffer. `fflush` mengirimnya. Baris kedua
menunggu di buffer lagi sampai `fclose`.

Saat `main` return, library melakukan flush dan menutup setiap file
yang masih terbuka, jadi program pendek yang lupa `fclose` biasanya
tidak kehilangan apa-apa. Tapi program yang crash kehilangan apa pun
yang ada di buffer-nya, dan program yang terus berjalan menahan
datanya dari siapa pun yang membaca file itu. Tutup setiap file saat
kamu selesai dengannya, dan cek hasil `fclose` untuk file yang kamu
tulis: tulisan yang tidak bisa terjadi dilaporkan di sana.

Layar juga punya buffer. `stdout` ke terminal dikirim di setiap
`'\n'`, dan `stderr` tidak di-buffer sama sekali, jadi pesan error
langsung muncul. Saat `stdout` pergi ke file atau pipe, ia dikirim
dalam blok besar; baris-baris `stdout` dan `stderr` lalu bisa keluar
dengan urutan yang berbeda dari di terminal.

## Mode

Argumen kedua `fopen`:

| Mode | Membuka untuk | Kalau file ada | Kalau tidak ada |
|---|---|---|---|
| `"r"` | membaca | membaca dari awal | gagal, `ENOENT` |
| `"w"` | menulis | mengosongkannya | membuatnya |
| `"a"` | menambah di akhir | tulisan pergi ke akhir | membuatnya |

Ada juga `"r+"`, `"w+"` dan `"a+"`, yang membuka untuk membaca dan
menulis sekaligus. Mereka untuk program yang mengubah file di
tempatnya, yang tidak dilakukan buku ini; buku ini membaca seluruh
file, mengubah datanya di memori, dan menulis file baru.

Huruf `b` di mode, seperti `"rb"` atau `"wb"`, berarti **binary**:
byte dibaca dan ditulis persis apa adanya. Di library C Windows, mode
teks mengubah `"\r\n"` menjadi `'\n'` saat membaca dan sebaliknya saat
menulis, dan `b` mematikannya. Di Linux tidak ada bedanya: `"rb"`
adalah `"r"`. Kamu akan melihat `b` di kode yang dibuat untuk jalan di
kedua sistem.

`"a"` untuk file yang terus bertambah, seperti log. Ini
`exercises/36/06-append.c`:

```c
// Chapter 36 example: add to the end of a file with mode "a". The
// program counts the lines already in runs.txt (a file that does not
// exist yet has none), then appends one more. Run it several times.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/36/06-append.c
// Run:     ./append

#include <stdio.h>

// Returns the number of lines in path; 0 when it cannot be opened.
int count_lines(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return 0;
    }
    int lines = 0;
    int c = fgetc(in);
    while (c != EOF) {
        if (c == '\n') {
            lines++;
        }
        c = fgetc(in);
    }
    fclose(in);
    return lines;
}

int main(void) {
    const char *path = "runs.txt";
    int run = count_lines(path) + 1;

    FILE *out = fopen(path, "a");
    if (out == NULL) {
        perror(path);
        return 1;
    }
    fprintf(out, "Run %d\n", run);
    if (fclose(out) == EOF) {
        perror(path);
        return 1;
    }

    printf("This is run %d.\n", run);
    return 0;
}
```

Tiga kali jalan:

```bash
./append
```

Output:

    This is run 1.

```bash
./append
```

Output:

    This is run 2.

```bash
./append
```

Output:

    This is run 3.

```bash
cat runs.txt
```

Output:

    Run 1
    Run 2
    Run 3

`count_lines` menganggap file yang tidak bisa dibuka sebagai file
kosong. Untuk jalan pertama itu benar, karena `runs.txt` belum ada,
tapi ia juga akan mulai menghitung lagi dari 1 kalau file-nya ada dan
tidak bisa dibaca. Soal 3 dari PR membedakan kedua kasus itu dengan
`errno`.

::: try-this
Ubah mode di `exercises/36/06-append.c` dari `"a"` menjadi `"w"`,
jalankan tiga kali, dan lihat `runs.txt` sesudah setiap kali jalan.
:::

## Di mana file dicari

`"scores.txt"` dan `"exercises/36/poem.txt"` adalah **path relatif**.
Mereka dicari dari **working directory**: folder tempat shell berada
saat ia menjalankan program, yang dicetak oleh `pwd`. Itu bukan folder
program, dan bukan folder file `.c`-nya. Semua contoh dijalankan dari
`~/c-work`, jadi `exercises/36/poem.txt` ditemukan. Jalankan program
yang sama dari folder lain dan file itu tidak ditemukan:

```bash
cd exercises
../read-lines
```

Output:

    exercises/36/poem.txt: No such file or directory

`../read-lines` menjalankan program di folder di atas, tapi working
directory sekarang `~/c-work/exercises`, dan tidak ada
`exercises/36/poem.txt` di dalamnya. File yang ditulis program, seperti
`scores.txt`, juga muncul di working directory.

Path yang diawali `/` adalah **path absolut**, dan tidak bergantung
pada working directory: `/home/budi/c-work/exercises/36/poem.txt`. Di
WSL, drive Windows ada di bawah `/mnt`, jadi `C:\Users\Budi\notes.txt`
adalah `/mnt/c/Users/Budi/notes.txt`. Menulis path absolut ke dalam
program mengikatnya ke satu komputer; Bab 37 mengambil nama file dari
baris perintah.

## Redirection atau `fopen`

Proyek 5 membaca teksnya dengan `<`:

    ./word-frequency < projects/05-word-frequency/sample.txt

Shell membuka file-nya dan menghubungkannya ke `stdin` program;
program tidak tahu bahwa ada file yang terlibat. `>` melakukan hal
yang sama untuk `stdout`:

```bash
./read-lines > lines.txt
head -n 3 lines.txt
```

Output:

     1: Rain on the tin roof,
     2: a kettle starts to sing,
     3: the cat goes to the window

`head -n 3` mencetak tiga baris pertama sebuah file. Bab 37 menulis
versi kecilnya.

| | `<`, `>`, `>>`, `2>` di shell | `fopen` di program |
|---|---|---|
| Siapa yang membuka file | shell, sebelum program mulai | program |
| Berapa file | satu input, satu output, satu stream error | sebanyak yang perlu |
| Siapa yang memilih nama | orang yang menjalankan program | program |
| Bisa di pipe (`\|`) | ya | tidak |
| Error kalau file tidak ada | shell yang melaporkan, program tidak pernah jalan | program yang melaporkan |

`>>` menambah di akhir, seperti mode `"a"`. `>` mengosongkan file
sebelum program mulai, bahkan kalau programnya lalu gagal:

```bash
cd exercises
../read-lines > lines.txt
```

Output:

    exercises/36/poem.txt: No such file or directory

Sesudahnya ada `lines.txt` kosong di folder `exercises`.

Program yang membaca `stdin` dan menulis `stdout` paling luwes: ia
bekerja dengan keyboard, dengan file lewat `<` dan `>`, dan di pipe.
Program yang butuh beberapa file, atau harus membaca dan menulis data
yang sama, memakai `fopen`. Bab 37 menggabungkan keduanya: alat yang
membaca file yang disebut di baris perintahnya, dan `stdin` kalau tidak
ada yang disebut.

## Membaca seluruh file

Untuk file yang muat di memori, membacanya ke dalam satu string sering
paling sederhana: seluruh teks lalu bisa dicari dengan `strstr` atau
ditelusuri dengan pointer. Ini `exercises/36/07-read-file.c`:

```c
// Chapter 36 example: read a whole file into one string on the heap.
// read_file grows its block with realloc, the way read_line of
// Chapter 29 does, but reads with fgetc from the file until EOF, so
// the string keeps every '\n'.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-file exercises/36/07-read-file.c
// Run:     ./read-file

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the whole content of path as a string, or NULL when the file
// cannot be opened or memory runs out. The caller must free it.
char *read_file(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return NULL;
    }

    size_t capacity = 64;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        fclose(in);
        return NULL;
    }

    int c = fgetc(in);
    while (c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                fclose(in);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    text[length] = '\0';
    fclose(in);
    return text;
}

int main(void) {
    const char *path = "exercises/36/poem.txt";
    char *text = read_file(path);
    if (text == NULL) {
        perror(path);
        return 1;
    }

    size_t bytes = strlen(text);
    int lines = 0;
    for (size_t i = 0; i < bytes; i++) {
        if (text[i] == '\n') {
            lines++;
        }
    }
    printf("%s: %zu bytes, %d lines\n", path, bytes, lines);
    printf("First line: %.*s\n", (int) strcspn(text, "\n"), text);

    const char *found = strstr(text, "sky");
    if (found != NULL) {
        printf("\"sky\" starts at byte %td\n", found - text);
    }

    free(text);
    return 0;
}
```

Output:

    exercises/36/poem.txt: 208 bytes, 9 lines
    First line: Rain on the tin roof,
    "sky" starts at byte 203

- **Cara membesarnya sama dengan `read_line`** dari Bab 29: mulai
  dengan blok kecil, gandakan dengan `realloc` ke `bigger` saat penuh,
  dan sisakan satu byte untuk `'\0'`.
- **`fgetc(in)`** membaca satu karakter dari file dan mengembalikannya
  sebagai `int`, atau `EOF` di akhir; `c` bertipe `int` dengan alasan
  yang sama seperti `getchar` di Bab 18. Loop-nya hanya berhenti di
  `EOF`, jadi `'\n'`-nya tetap ada di teks.
- **Setiap jalan keluar menutup file.** Saat `malloc` atau `realloc`
  gagal, fungsi membebaskan apa yang ia punya dan menutup `in` sebelum
  mengembalikan `NULL`. Fungsi yang membuka file bertanggung jawab
  menutupnya, sama seperti membebaskan memori yang ia alokasikan.
- **`read_file` mengembalikan `NULL` untuk dua kegagalan yang
  berbeda.** `main` memanggil `perror`, yang teksnya cocok untuk
  `fopen` yang gagal; sesudah `malloc` yang gagal, C tidak menjanjikan
  bahwa `errno` mengatakannya. Bab 38 menunjukkan bagaimana sebuah
  fungsi bisa melaporkan kegagalan yang mana.

Seluruh file di memori tidak masalah untuk file teks, yang jarang lebih
dari beberapa megabyte. Untuk file yang lebih besar, baca satu baris
atau satu blok setiap kali.

## Record: satu item per baris

Daftar struct bisa disimpan sebagai teks: satu **record** per baris,
dan member-nya, **field**-nya, dipisahkan oleh karakter yang tidak
pernah muncul di datanya. Bab ini memakai `|`.
`exercises/36/stock.txt` ditulis di editor, dengan dua kesalahan di
dalamnya:

    rice|12|1.25
    cooking oil|4|2.80
    eggs (box of 10)|7|1.90
    salt|ten|0.40
    |3|0.75
    sugar|5|1.10

Ini `exercises/36/08-records.c`:

```c
// Chapter 36 example: records in a text file, one per line, with the
// fields separated by '|'. load_items reads each line with fgets and
// takes it apart with sscanf; a line that does not fit is reported on
// stderr with its line number and skipped. save_items writes the
// records back with fprintf in the same format.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o records exercises/36/08-records.c
// Run:     ./records

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 20

struct item {
    char name[30];
    int quantity;
    double price;
};

// Reads up to capacity items from path into items and stores how many
// through count. Returns false when the file cannot be opened.
bool load_items(const char *path, struct item items[], size_t capacity, size_t *count) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }

    char line[100] = "";
    int number = 0;
    *count = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        if (*count == capacity) {
            fprintf(stderr, "%s:%d: more than %zu items, the rest is skipped\n",
                    path, number, capacity);
            break;
        }
        struct item *it = &items[*count];
        if (sscanf(line, "%29[^|]|%d|%lf", it->name, &it->quantity, &it->price) != 3) {
            fprintf(stderr, "%s:%d: not name|quantity|price, skipped: %s\n",
                    path, number, line);
            continue;
        }
        (*count)++;
    }

    fclose(in);
    return true;
}

// Writes count items to path, one per line. Returns false when the file
// cannot be written.
bool save_items(const char *path, const struct item items[], size_t count) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        fprintf(out, "%s|%d|%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    struct item items[MAX_ITEMS];
    size_t count = 0;

    if (!load_items("exercises/36/stock.txt", items, MAX_ITEMS, &count)) {
        return 1;
    }

    double total = 0.0;
    for (size_t i = 0; i < count; i++) {
        double value = items[i].quantity * items[i].price;
        printf("%-18s %3d x %5.2f = %6.2f\n",
               items[i].name, items[i].quantity, items[i].price, value);
        total += value;
    }
    printf("%zu items, total %.2f\n", count, total);

    items[0].quantity += 10;
    if (!save_items("stock-saved.txt", items, count)) {
        return 1;
    }
    printf("Saved to stock-saved.txt.\n");
    return 0;
}
```

Output:

    exercises/36/stock.txt:4: not name|quantity|price, skipped: salt|ten|0.40
    exercises/36/stock.txt:5: not name|quantity|price, skipped: |3|0.75
    rice                12 x  1.25 =  15.00
    cooking oil          4 x  2.80 =  11.20
    eggs (box of 10)     7 x  1.90 =  13.30
    sugar                5 x  1.10 =   5.50
    4 items, total 45.00
    Saved to stock-saved.txt.

Dan file yang ditulisnya, dengan beras 10 lebih banyak:

```bash
cat stock-saved.txt
```

Output:

    rice|22|1.25
    cooking oil|4|2.80
    eggs (box of 10)|7|1.90
    sugar|5|1.10

- **`%29[^|]`** adalah **scanset**: ia membaca karakter selama
  karakter itu bukan `|`, paling banyak 29, ke dalam array `char`.
  Spasi ikut dibaca, jadi `cooking oil` adalah satu nama. Ia menyimpan
  `'\0'` sesudahnya, jadi lebarnya harus menyisakan tempat untuk itu:
  29 untuk `char name[30]`. Seperti `%s`, ia menerima array tanpa `&`.
- **`|` di format** harus cocok dengan `|` di baris. Lalu `%d` membaca
  jumlahnya dan `%lf` harganya: `sscanf` butuh `%lf` untuk `double`,
  sementara `printf` memakai `%f`.
- **`!= 3`** menangkap kedua baris yang salah. Di `salt|ten|0.40`, `%d`
  gagal di `t`, dan `sscanf` mengembalikan 1. Di `|3|0.75`, `%[`
  langsung gagal, karena ia harus membaca paling sedikit satu
  karakter, dan mengembalikan 0.
- **Pesannya menyebut file dan nomor barisnya** dalam bentuk
  `path:line:`, bentuk yang dipakai GCC untuk error-nya. Program
  melanjutkan ke baris berikutnya: satu baris yang salah tidak membuat
  seluruh file hilang.
- **`struct item *it = &items[*count];`** menunjuk ke struct kosong
  berikutnya, jadi `sscanf` menulis langsung ke member-nya. Baris yang
  gagal meninggalkan sampah di struct itu, tapi `*count` tidak
  bertambah, dan baris berikutnya menimpanya.
- **`save_items`** menulis format yang sama kembali dengan `fprintf`,
  jadi file yang disimpan bisa dimuat lagi. `%.2f` menjaga harga
  seperti saat ditulis.

Pemisah lain bekerja sama. Dengan tab, `"%29[^\t]\t%d\t%lf"` membaca
field-nya. Apa pun pemisahnya, ia tidak boleh muncul di dalam field:
nama dengan `|` di dalamnya akan merusak format ini. Koma pilihan yang
buruk karena alasan itu, karena nama dan alamat mengandung koma. Cara
memecah dengan `strchr` dari Bab 28 adalah cara lain untuk membongkar
baris, dan bisa menangani field kosong, yang tidak bisa dilakukan
`%[`.

### `fscanf`, dan kenapa buku ini tidak memakainya

`fscanf(in, format, ...)` adalah `sscanf` yang membaca langsung dari
stream, dan bisa menggantikan `fgets` ditambah `sscanf`:

```c
while (fscanf(in, "%29[^|]|%d|%lf\n", it->name, &it->quantity, &it->price) == 3) {
```

Ia bekerja pada file tanpa kesalahan. Pada `salt|ten|0.40`, `fscanf`
berhenti di `t` dari `ten`, dengan sisa barisnya belum terbaca.
Pemanggilan berikutnya mulai di tengah baris yang salah, dan setiap
baris sesudahnya bisa terbaca keliru. Tidak ada juga nomor baris untuk
dilaporkan, karena `fscanf` tidak peduli di mana baris mulai dan
berakhir: `\n` di format-nya melewati white space sebanyak apa pun,
termasuk baris kosong.

`fgets` mengambil tepat satu baris, dan `sscanf` hanya bisa gagal di
dalamnya, jadi satu baris yang salah tetap satu baris yang salah. Ini
masalah `scanf` di Bab 15, yang meninggalkan sisa baris untuk
pembacaan berikutnya, dan jawabannya sama: `fgets` (atau `read_line`)
untuk barisnya, `sscanf` untuk field-nya.

::: try-this
Edit `exercises/36/stock.txt` di VS Code: tambahkan baris dengan nama
lebih dari 29 karakter, dan satu dengan harga tapi tanpa jumlah.
Jalankan `exercises/36/08-records.c` dan jelaskan apa yang terjadi pada
masing-masing. Lalu jadikan `stock-saved.txt` file yang dimuat `main`,
supaya setiap kali jalan menambah 10 beras lagi.
:::

## Langkah-langkahnya, di satu tempat

| Langkah | Kode |
|---|---|
| Buka | `FILE *f = fopen(path, "r");` (atau `"w"`, `"a"`) |
| Cek | `if (f == NULL) { perror(path); return 1; }` |
| Baca baris | `while (fgets(line, sizeof line, f) != NULL)` |
| Buang akhir baris | `line[strcspn(line, "\r\n")] = '\0';` |
| Field | `if (sscanf(line, "%29[^\|]\|%d", name, &n) != 2)` |
| Tulis | `fprintf(f, "%s\|%d\n", name, n);` |
| Tutup | `fclose(f);`, dan untuk file yang ditulis `if (fclose(f) == EOF)` |
| Error | `fprintf(stderr, ...)` atau `perror(...)` |

## PR

File PR ada di `exercises/36/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Jalankan dari `~/c-work`, supaya path di
dalamnya ditemukan; file yang mereka tulis juga muncul di sana.

::: homework
### Soal 1 — File daftar belanja

Buka `exercises/36/homework/01-shopping-list.c`. Tulis `save_list`,
yang menulis item-item ke file sebagai daftar bernomor dan
mengembalikan `false` sesudah `perror` kalau tidak bisa. `main`
menyimpan daftarnya dan mencetak file-nya kembali:

    Saved 4 items to shopping.txt.
    1. rice
    2. eggs
    3. cooking oil
    4. bananas

Lalu ubah path-nya menjadi `"no-such-folder/shopping.txt"` dan
jalankan lagi.

### Soal 2 — Baris terpanjang

Buka `exercises/36/homework/02-longest-line.c`. Tulis `longest_line`,
yang mencari nomor dan teks baris terpanjang di sebuah file. Untuk
puisinya, dan untuk file yang tidak ada:

    Line 5 is the longest (28 characters): small rivers down the glass.
    missing.txt: No such file or directory

### Soal 3 — Daftar nilai yang mengingat

Buka `exercises/36/homework/03-scores.c`. Tulis `list_load` dan
`list_save` untuk `struct int_list` dari Bab 32, dengan satu angka per
baris. File yang belum ada adalah daftar kosong, bukan error. Setiap
kali jalan menambah satu nilai:

```bash
./scores
```

Output:

    New score: 80
    Scores: [80] (1 used, capacity 4)
    Average: 80.0

```bash
./scores
```

Output:

    New score: 92
    Scores: [80, 92] (2 used, capacity 4)
    Average: 86.0

### Soal 4 — Nilai dengan baris yang salah

Buka `exercises/36/homework/04-grades.c`. Baca record di
`exercises/36/homework/grades.txt`, `name|score`, cetak yang benar dan
rata-ratanya, dan laporkan setiap baris yang salah di `stderr` dengan
nomor barisnya. Output yang diharapkan ada di file-nya.

### Tantangan — Memberi nomor baris

Buka `exercises/36/homework/05-number-lines.c`. Ubah `read_line` supaya
membaca dari `FILE *` dan membuang `'\r'`, lalu salin puisinya ke
`poem-numbered.txt` dengan nomor baris di depan setiap baris. Kedua
file terbuka bersamaan; setiap jalan keluar dari `main` menutup apa
yang dibukanya. Periksa dengan AddressSanitizer.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](36-files-solutions.html).
