# 38. Menangani error

Program yang membaca file, argumen dan input yang diketik bertemu hal
yang tidak bisa dikendalikannya: file yang tidak ada, disk yang penuh,
baris berisi `12x` di tempat yang seharusnya angka, memori yang habis.
Semua itu bukan bug di program. Itu adalah **error**: hal yang salah
saat program berjalan, dan program yang baik mengharapkannya,
menyadarinya, mengatakan apa yang terjadi, lalu berhenti atau
melanjutkan dengan cara yang masuk akal.

Banyak bahasa punya **exception**: fungsi yang gagal melemparnya, dan
program melompat ke kode yang menangkapnya, atau berhenti dengan sebuah
pesan. C tidak punya yang seperti itu. Di C, fungsi yang gagal
mengatakannya lewat nilai return-nya, dan tidak terjadi apa-apa kalau
pemanggilnya tidak melihatnya. Kegagalan yang tidak diperiksa siapa pun
terjadi diam-diam: program berjalan terus dengan pointer `NULL`, file
yang setengah tertulis, atau angka yang bukan angka yang diketik
pengguna.

Bab ini membahas:

1. Cara-cara fungsi C melaporkan kegagalan, dan cara mana yang dipakai
   buku ini.
2. Mengatakan kegagalan yang mana.
3. Memeriksa setiap pemanggilan yang bisa gagal, termasuk `fprintf`
   dan `fclose`.
4. Pesan error dan exit status.
5. `strtol`, dan `parse_int`, pembaca angka yang dipakai di sisa buku
   ini.
6. Membereskan sumber daya saat error, dengan satu jalan keluar dan
   `goto`.
7. `assert`, untuk kesalahan di program itu sendiri.

Contoh-contohnya ada di `exercises/38/`.

## Empat cara melaporkan kegagalan

Program dan library C memakai empat gaya. Keempatnya ada di
`exercises/38/01-error-styles.c`:

```c
// Chapter 38 example: four ways a C function reports that it failed.
//   1. It returns bool, and hands the result back through a pointer.
//   2. It returns a pointer, and NULL means failure.
//   3. It returns a number, and -1 means failure.
//   4. A library function sets errno, and strerror turns it into text.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o error-styles exercises/38/01-error-styles.c
// Run:     ./error-styles

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Style 1. Stores a / b in *result. Returns false, and leaves *result
// unchanged, when b is 0.
bool divide(int a, int b, int *result) {
    if (b == 0) {
        return false;
    }
    *result = a / b;
    return true;
}

// Style 2. Returns a new copy of text, or NULL when there is not enough
// memory. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Style 3. Returns the index of the first wanted in text, or -1 if there
// is none. A real index is never negative.
int find_char(const char *text, char wanted) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == wanted) {
            return (int) i;
        }
    }
    return -1;
}

int main(void) {
    int quotient = 0;
    if (divide(7, 0, &quotient)) {
        printf("1. 7 / 0 is %d\n", quotient);
    } else {
        printf("1. divide failed: cannot divide by zero\n");
    }

    char *copy = copy_string("hello");
    if (copy == NULL) {
        printf("2. copy_string failed: not enough memory\n");
    } else {
        printf("2. copy_string made \"%s\"\n", copy);
        free(copy);
    }

    int at = find_char("hello", 'z');
    if (at == -1) {
        printf("3. find_char failed: no 'z' in \"hello\"\n");
    } else {
        printf("3. find_char found 'z' at %d\n", at);
    }

    // Style 4. fopen returns NULL, and errno says why.
    FILE *file = fopen("no-such-file.txt", "r");
    if (file == NULL) {
        int saved = errno;              // the next library call may change errno
        printf("4. fopen failed: errno is %d\n", saved);
        printf("4. strerror(errno) is \"%s\"\n", strerror(saved));
        errno = saved;
        perror("4. perror says");
    } else {
        fclose(file);
    }
    return 0;
}
```

Output:

    1. divide failed: cannot divide by zero
    2. copy_string made "hello"
    3. find_char failed: no 'z' in "hello"
    4. fopen failed: errno is 2
    4. strerror(errno) is "No such file or directory"
    4. perror says: No such file or directory

| Gaya | Kegagalan terlihat seperti | Dipakai oleh |
|---|---|---|
| Return `bool`, hasil lewat pointer | `false` | fungsi-fungsi buku ini sejak Bab 26 |
| Return pointer | `NULL` | `malloc`, `fopen`, `fgets`, `strchr`, `copy_string` |
| Return angka | nilai yang tidak mungkin jadi jawaban: `-1`, `EOF`, jumlah yang terlalu kecil | `find_char`, `fprintf` (negatif), `fclose` (`EOF`), `sscanf` |
| Mengatur `errno` | `errno` berisi nomor error | sebagian besar fungsi yang berbicara dengan sistem, bersama salah satu gaya di atas |

- **`bool` dan pointer** adalah gaya buku ini. Nilai return hanya
  mengatakan "berhasil atau tidak", dan hasilnya dikirim terpisah,
  jadi setiap hasil boleh, termasuk 0 dan -1. `divide` tidak bisa
  memakai -1 untuk "gagal": -1 adalah jawaban sungguhan dari `-7 / 7`.
- **`NULL`** cocok kalau hasilnya memang pointer. `NULL` tidak bisa
  mengatakan kenapa: `copy_string` me-return `NULL` hanya karena satu
  alasan, jadi itu tidak masalah, tapi lihat bagian berikutnya.
- **Angka khusus** cocok kalau ada nilai yang tidak pernah menjadi
  jawaban sungguhan. Indeks tidak pernah negatif, jadi -1 bebas
  dipakai. Bahayanya, `-1` terlihat seperti angka: kode yang lupa
  memeriksanya memakainya sebagai indeks.
- **`errno`** bukan cara melaporkan kegagalan yang berdiri sendiri. Ia
  adalah `int` global dari `<errno.h>`, yang diisi fungsi library
  dengan nomor error saat gagal, dan nilai return-nya tetap yang
  mengatakan *apakah* fungsi itu gagal. `strerror(errno)` (dari
  `<string.h>`) mengubah nomornya menjadi teks, dan `perror("teks")`
  mencetak teks itu, titik dua, dan pesan tersebut ke `stderr`
  (Bab 36).

Tiga aturan untuk `errno`:

- **Lihat hanya setelah sebuah pemanggilan gagal.** Pemanggilan yang
  berhasil bisa membiarkan `errno` atau mengubahnya; nilainya tidak
  berarti apa-apa saat itu.
- **Lihat segera.** Pemanggilan library berikutnya, bahkan `printf`,
  bisa mengubahnya. `01-error-styles.c` menyimpannya dulu di `saved`,
  seperti di Bab 36.
- **Tidak semua fungsi mengaturnya.** Standar C mengatakan `malloc`
  tidak wajib mengatur `errno` saat gagal (glibc melakukannya, tapi
  kode tidak boleh mengandalkannya), dan fungsi buatanmu sendiri sama
  sekali tidak mengaturnya.

## Kegagalan yang mana?

`read_file` dari Bab 36 me-return `NULL` baik ketika file tidak bisa
dibuka maupun ketika memori habis, dan `main` tidak bisa membedakannya;
`read_line` punya masalah yang sama dengan akhir file dan kegagalan
memori. Fungsi yang bisa gagal dengan lebih dari satu cara bisa
me-return sebuah `enum` (Bab 33) yang menamai kegagalannya, dan
mengembalikan hasilnya lewat pointer. Ini
`exercises/38/02-which-failure.c`:

```c
// Chapter 38 example: a function that can fail in more than one way
// says which way with an enum. read_file of Chapter 36 returned NULL
// both when the file could not be opened and when memory ran out; this
// version returns a result code and hands the text back through a
// pointer.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o which-failure exercises/38/02-which-failure.c
// Run:     ./which-failure exercises/36/poem.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum read_result {
    READ_OK,
    READ_CANNOT_OPEN,       // errno says why
    READ_NO_MEMORY,
    READ_RESULT_COUNT
};

// Reads the whole file at path into a new string and stores its address
// in *text. Returns READ_OK, or which step failed; then *text is left
// unchanged. The caller must free the string.
enum read_result read_file(const char *path, char **text) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return READ_CANNOT_OPEN;
    }

    size_t capacity = 64;
    size_t length = 0;
    char *buffer = malloc(capacity);
    if (buffer == NULL) {
        fclose(in);
        return READ_NO_MEMORY;
    }

    int c = fgetc(in);
    while (c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(buffer, capacity * 2);
            if (bigger == NULL) {
                free(buffer);
                fclose(in);
                return READ_NO_MEMORY;
            }
            buffer = bigger;
            capacity *= 2;
        }
        buffer[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    buffer[length] = '\0';
    fclose(in);
    *text = buffer;
    return READ_OK;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *text = NULL;
    enum read_result result = read_file(argv[1], &text);
    switch (result) {
        case READ_OK:
            printf("%s: %zu bytes\n", argv[1], strlen(text));
            free(text);
            break;
        case READ_CANNOT_OPEN:
            fprintf(stderr, "which-failure: %s: %s\n", argv[1], strerror(errno));
            break;
        case READ_NO_MEMORY:
            fprintf(stderr, "which-failure: %s: not enough memory\n", argv[1]);
            break;
        case READ_RESULT_COUNT:
            break;
    }

    if (result != READ_OK) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
./which-failure exercises/36/poem.txt
```

Output:

    exercises/36/poem.txt: 208 bytes

```bash
./which-failure missing.txt
```

Output:

    which-failure: missing.txt: No such file or directory

- **`READ_OK` adalah enumerator pertama**, jadi nilainya 0. Setiap
  kegagalan punya nama sendiri, dan komentar di `READ_CANNOT_OPEN`
  mengatakan bahwa `errno` berlaku untuknya.
- **`*text` hanya diisi saat berhasil**, seperti pada gaya `bool`. Saat
  gagal tidak ada yang perlu dibebaskan.
- **`switch`-nya punya case untuk setiap enumerator** dan tanpa
  `default`, seperti di Bab 33, jadi jenis kegagalan baru yang
  ditambahkan ke enum membuat `-Wswitch` menunjuk ke `switch` ini.

Buku ini tetap memakai `bool` sebagai bawaan dan memakai enum hanya
ketika pemanggil bertindak berbeda untuk kegagalan yang berbeda. Sering
pemanggil melakukan hal yang sama untuk semuanya (cetak pesan,
menyerah), dan kalau begitu `bool` dengan pesan yang dicetak di dalam
fungsi, seperti nanti di bab ini, lebih sederhana.

## Periksa setiap pemanggilan yang bisa gagal

Aturannya singkat: **setiap pemanggilan yang bisa gagal diperiksa**,
dan pemeriksaan itu yang memutuskan apa yang terjadi selanjutnya.
Pemanggilan yang dipakai buku ini yang bisa gagal:

| Pemanggilan | Kegagalan | Alasan yang biasa |
|---|---|---|
| `malloc`, `calloc`, `realloc` | `NULL` | memori tidak cukup |
| `fopen` | `NULL` | file tidak ada, tidak ada izin, folder tidak ada |
| `fgets` | `NULL` | akhir input, atau error saat membaca: `ferror` membedakannya |
| `fgetc`, `getchar` | `EOF` | sama |
| `fprintf`, `printf` | angka negatif | disk penuh, file sudah ditutup |
| `fclose` pada file yang kamu tulis | `EOF` | bagian terakhir buffer tidak bisa ditulis |
| `sscanf` | konversi lebih sedikit dari yang diminta | teksnya tidak cocok |
| `strtol` | lihat di bawah | teksnya bukan angka, atau terlalu besar |

`fclose` adalah yang sering mengejutkan. Output ke file menunggu di
buffer (Bab 36), jadi `fprintf` biasanya hanya menyalin byte ke
memori. Penulisan sebenarnya terjadi saat buffer penuh, dan untuk
potongan terakhir, di `fclose`. Kalau disk penuh, di saat itulah ia
gagal. Ini `exercises/38/03-save-numbers.c`:

```c
// Chapter 38 example: writing a file and checking every call that can
// fail: fopen, each fprintf, and fclose. Errors go to stderr in the form
// "save-numbers: what failed: reason", and the exit status tells the
// shell whether the file was written.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o save-numbers exercises/38/03-save-numbers.c
// Run:     ./save-numbers numbers.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *path = argv[1];

    FILE *out = fopen(path, "w");
    if (out == NULL) {
        fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= 1000; i++) {
        if (fprintf(out, "%d\n", i) < 0) {
            fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
            fclose(out);
            return EXIT_FAILURE;
        }
    }

    // fclose writes what is still waiting in the buffer, so it can fail.
    if (fclose(out) == EOF) {
        fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    printf("Wrote 1000 numbers to %s.\n", path);
    return EXIT_SUCCESS;
}
```

Linux punya file yang selalu berperilaku seperti disk penuh,
`/dev/full`. Menulis ke sana gagal dengan "No space left on device",
yang membuatnya cocok untuk men-test pemeriksaan penulisan:

```bash
./save-numbers numbers.txt
```

Output:

    Wrote 1000 numbers to numbers.txt.

```bash
./save-numbers /dev/full
```

Output:

    save-numbers: /dev/full: No space left on device

```bash
./save-numbers no-dir/numbers.txt
```

Output:

    save-numbers: no-dir/numbers.txt: No such file or directory

```bash
./save-numbers /numbers.txt
```

Output:

    save-numbers: /numbers.txt: Permission denied

Dengan `/dev/full`, `fopen` berhasil, dan seribu `fprintf` juga
berhasil: angka-angkanya hanya mengisi 3.893 byte, yang muat di
buffer. Error-nya datang dari `fclose`. Tanpa pemeriksaan terakhir
itu, program akan mencetak `Wrote 1000 numbers` tentang file yang
tidak berisi apa-apa.

::: try-this
Ubah loop di `exercises/38/03-save-numbers.c` supaya menulis 100.000
angka, compile, lalu jalankan dengan `/dev/full`. Pemeriksaan mana
yang sekarang melaporkan error? Lalu hapus pemeriksaan pada `fclose`
dan jalankan versi aslinya dengan `/dev/full`: apa yang dicetaknya?
:::

## Pesan error dan exit status

### Pesannya

Setiap pesan error di buku ini punya bentuk yang sama, bentuk yang
dipakai sebagian besar alat baris perintah:

    program: apa yang gagal: alasan

- **`program`** adalah nama alatnya. Ketika satu alat menjalankan alat
  lain, atau sebuah script menjalankan sepuluh alat, nama itu
  mengatakan siapa yang mengeluh.
- **`apa yang gagal`** adalah hal yang sedang dikerjakannya: nama
  file, sebuah baris, sebuah argumen.
  `save-numbers: No space left on device` tidak mengatakan file yang
  mana.
- **`alasan`** adalah `strerror(errno)` kalau pemanggilan yang gagal
  mengatur `errno`, atau teks pendek buatanmu sendiri
  (`not a whole number`) kalau tidak.

Pesannya dikirim ke **`stderr`**. Pengguna yang mengirim output ke
file dengan `> out.txt` tetap melihat error-nya di terminal, dan
file-nya hanya berisi output sungguhan. Pesan usage dari Bab 37 juga
dikirim ke `stderr`; ia memakai `argv[0]`, nama yang dipakai untuk
menjalankan program, jadi ia menampilkan `./save-numbers`.

### Exit status

Sejak Bab 18, `main` me-return 1 ketika program tidak bisa
menyelesaikan tugasnya, dan Bab 37 menuliskannya sebagai
`EXIT_FAILURE`. Nilai itu adalah **exit status** program: shell
menyimpannya di `$?` sampai perintah berikutnya selesai.

```bash
./save-numbers numbers.txt
```

Output:

    Wrote 1000 numbers to numbers.txt.

```bash
echo $?
```

Output:

    0

```bash
./save-numbers /dev/full
```

Output:

    save-numbers: /dev/full: No space left on device

```bash
echo $?
```

Output:

    1

0 berarti berhasil; nilai lain berarti gagal. `EXIT_SUCCESS` adalah 0
dan `EXIT_FAILURE` adalah 1 di Linux. Beberapa alat memakai nilai
bukan-nol yang berbeda untuk kegagalan yang berbeda (`grep` me-return
1 untuk "tidak ada yang ditemukan" dan 2 untuk error), yang hanya
sepadan kalau pemanggil perlu membedakannya; buku ini memakai
`EXIT_FAILURE` untuk semuanya.

Shell memakai status untuk memutuskan apa yang dijalankan berikutnya.
`&&` menjalankan perintah kedua hanya kalau yang pertama berhasil,
`||` hanya kalau gagal:

```bash
./save-numbers out.txt && echo saved
```

Output:

    Wrote 1000 numbers to out.txt.
    saved

```bash
./save-numbers /dev/full && echo saved
```

Output:

    save-numbers: /dev/full: No space left on device

```bash
./save-numbers /dev/full || echo "not saved"
```

Output:

    save-numbers: /dev/full: No space left on device
    not saved

Script yang menjalankan sebuah alat lalu melanjutkan seolah-olah
berhasil, padahal alat itu me-return 0 setelah gagal, menimbulkan
kerusakan belakangan. Exit status sebuah alat adalah bagian dari apa
yang dijanjikannya, sama seperti output-nya. Dua exit status yang
sudah pernah kamu lihat datang dari tempat lain: AddressSanitizer
mengubah status menjadi 1 kalau menemukan leak (Bab 30), dan program
yang dihentikan oleh `abort`, seperti di bagian `assert` di bawah,
berakhir dengan 134.

### Berakhir dari dalam fungsi

Kegagalan biasanya terlihat jauh di dalam suatu fungsi, sedangkan
status-nya di-return oleh `main`. Cara buku ini adalah meneruskan
kegagalan ke atas: fungsi me-return `false` (setelah mencetak pesan,
atau menyerahkan itu ke pemanggilnya), setiap pemanggil memeriksanya
dan ikut me-return `false`, dan `main` mengubahnya menjadi
`EXIT_FAILURE`, seperti yang dilakukan `copy_file` dan `main` nanti di
bab ini.

`exit(EXIT_FAILURE);` dari `<stdlib.h>` mengakhiri program saat itu
juga, dari fungsi mana pun. Ini menggoda, dan buku ini tidak
memakainya di luar `main`: para pemanggil tidak pernah mendapat
kesempatan membebaskan memori atau menutup dan memeriksa file-nya, dan
fungsi yang bisa mengakhiri seluruh program tidak bisa di-test untuk
kegagalannya (Bab 39). Di `main` ia boleh, karena di sana artinya sama
dengan `return`.

## Mengubah teks menjadi angka: `strtol`

Bab 14 memakai `atoi`, yang me-return 0 untuk `"0"` dan juga untuk
`"abc"`. Bab 16 beralih ke `sscanf(line, "%d", &n)`, yang melaporkan
apakah ia menemukan angka, tapi menganggap `17 x` sebagai 17.
`parse_int` dari Bab 37 menambahkan `" %c"` untuk menangkap teks
sesudah angka. Tinggal satu masalah, seperti kata Bab 37: angka yang
terlalu besar untuk `int`. Untuk `%d`, standar C mengatakan angka di
luar jangkauan adalah undefined behaviour, dan `sscanf` milik glibc
mengubah `3000000000` menjadi -1294967296 dan `99999999999999999999`
menjadi -1, dan tetap me-return 1, "satu angka ditemukan".

`strtol` ("string to long"), dari `<stdlib.h>`, melaporkan semuanya:

```c
long strtol(const char *text, char **end, int base);
```

- Ia melewati spasi di awal, membaca `+` atau `-` kalau ada, lalu
  sebanyak mungkin digit, dalam basis `base` (10 untuk angka biasa).
- Ia me-return angkanya sebagai `long`.
- Ia menyimpan di `*end` alamat karakter pertama yang tidak
  dipakainya. Kalau sama sekali tidak menemukan digit, `*end` adalah
  `text` itu sendiri.
- Kalau angkanya tidak muat di `long`, ia me-return `LONG_MAX` atau
  `LONG_MIN` dan mengatur `errno` menjadi `ERANGE`. Kalau muat, ia
  membiarkan `errno`, jadi pemanggil mengatur `errno = 0` sebelum
  memanggilnya.

`exercises/38/04-strtol.c` menunjukkan apa yang dilaporkannya untuk
berbagai teks:

```c
// Chapter 38 example: what strtol reports. For each text it prints the
// value, how many characters strtol used (end - text), whether errno
// was set to ERANGE, and the rest of the text after the number.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o strtol exercises/38/04-strtol.c
// Run:     ./strtol

#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void show(const char *text) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    char shown[30] = "";
    snprintf(shown, sizeof shown, "[%s]", text);
    printf("%-24s %20ld %5td  ", shown, value, end - text);
    if (errno == ERANGE) {
        printf("ERANGE ");
    } else {
        printf("0      ");
    }
    printf("[%s]\n", end);
}

int main(void) {
    printf("%-24s %20s %5s  %-7s%s\n", "text", "value", "used", "errno", "rest");
    show("42");
    show("-17");
    show("  8");
    show("12abc");
    show("12 ");
    show("abc");
    show("");
    show("-");
    show("3000000000");
    show("99999999999999999999");
    return 0;
}
```

Output:

    text                                    value  used  errno  rest
    [42]                                       42     2  0      []
    [-17]                                     -17     3  0      []
    [  8]                                       8     3  0      []
    [12abc]                                    12     2  0      [abc]
    [12 ]                                      12     2  0      [ ]
    [abc]                                       0     0  0      [abc]
    []                                          0     0  0      []
    [-]                                         0     0  0      [-]
    [3000000000]                       3000000000    10  0      []
    [99999999999999999999]    9223372036854775807    20  ERANGE []

Setiap baris menjawab satu pertanyaan:

- **Apakah ada digit?** `used` bernilai 0 untuk `abc`, teks kosong dan
  `-` saja: `end` tetap di `text`, dan nilai 0 tidak berarti apa-apa.
- **Apakah ada sesuatu setelah angkanya?** `rest` tidak kosong untuk
  `12abc` dan `12 `. `strtol` berhenti di karakter pertama yang bukan
  digit dan puas dengan apa yang sudah didapatnya; pemanggil yang
  memutuskan apakah sisanya boleh.
- **Apakah muat?** `99999999999999999999` terlalu besar bahkan untuk
  `long`: `ERANGE`, dan nilainya `LONG_MAX`. `3000000000` muat di
  `long`, yang berukuran 8 byte di Linux 64-bit, tapi tidak di `int`;
  pemeriksaan itu juga tugas pemanggil. (Di compiler Windows `long`
  berukuran 4 byte, dan di sana `3000000000` sudah memberi `ERANGE`.)
- `end - text` adalah selisih pointer, dicetak dengan `%td` (Bab 27).

### `parse_int`

Semua pemeriksaan itu masuk ke satu fungsi, yang ditulis sekali.
`exercises/38/05-parse-int.c`:

```c
// Chapter 38 example: parse_int, a strtol wrapper that accepts a line
// only when all of it is one whole number that fits in an int. The rest
// of the book uses it instead of atoi. Each input line is checked and
// the result printed.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parse-int exercises/38/05-parse-int.c
// Run:     ./parse-int
// End the input with Ctrl+D on a new line.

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

int main(void) {
    char line[50] = "";
    int number = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (parse_int(line, &number)) {
            printf("[%s] -> %d\n", line, number);
        } else {
            printf("[%s] -> not a whole number\n", line);
        }
    }
    return 0;
}
```

```bash
printf '42\n-17\n  8\n12abc\n12 \n\nabc\n+5\n0x1F\n2147483647\n2147483648\n-2147483648\n-2147483649\n99999999999999999999\n' | ./parse-int
```

Output:

    [42] -> 42
    [-17] -> -17
    [  8] -> 8
    [12abc] -> not a whole number
    [12 ] -> not a whole number
    [] -> not a whole number
    [abc] -> not a whole number
    [+5] -> 5
    [0x1F] -> not a whole number
    [2147483647] -> 2147483647
    [2147483648] -> not a whole number
    [-2147483648] -> -2147483648
    [-2147483649] -> not a whole number
    [99999999999999999999] -> not a whole number

Pemeriksaannya, berurutan:

1. **`end == text`**: tidak ada digit. Ini mencakup teks kosong,
   `abc`, `-` dan baris yang hanya berisi spasi.
2. **`*end != '\0'`**: ada sesuatu setelah angkanya. Seluruh teks
   harus berupa angka, jadi `12abc`, `12 `, `4.5` dan `0x1F` gagal.
   Karena itu newline dari `fgets` harus dihapus dulu: `"42\n"` punya
   `'\n'` setelah angkanya.
3. **`errno == ERANGE`**: terlalu besar untuk `long`.
4. **`value < INT_MIN || value > INT_MAX`**: muat di `long` tapi tidak
   di `int`. `INT_MIN` dan `INT_MAX` berasal dari `<limits.h>`
   (Bab 12). Konversi `(int) value` baru aman setelah pemeriksaan ini.

`*out` hanya ditulis di akhir, ketika semua pemeriksaan lolos;
pemanggil yang mendapat `false` tetap punya nilai lamanya. Spasi
sebelum angka diterima, karena `strtol` melewatinya; spasi sesudahnya
tidak. Itu sebuah pilihan, ditulis di komentar di atas fungsinya, dan
Bab 39 men-test-nya. Versi Bab 37 juga menerima spasi sesudah angka;
versi ini lebih ketat, dan selebihnya bisa langsung menggantikannya:
nama yang sama, parameter yang sama, arti `true` dan `false` yang sama.

Mulai sekarang, buku ini membaca bilangan bulat dengan `parse_int`:
baris atau argumen masuk, `true` atau `false` keluar. `atoi` untuk teks
yang ditulis program itu sendiri; `sscanf` tetap untuk baris dengan
beberapa nilai dalam bentuk yang tetap. `strtod` melakukan hal yang
sama untuk `double`, dengan pemeriksaan `end` dan `ERANGE` yang sama.

::: try-this
Beri `exercises/38/05-parse-int.c` baris `-0`, baris `000042`, dan
baris berisi 60 digit. Jelaskan setiap hasilnya. (Untuk yang terakhir,
ingat ukuran `line`.)
:::

## Membereskan saat error

Fungsi yang membuka dua file lalu gagal di tengah jalan harus menutup
apa yang sudah dibukanya sebelum return. Dengan `return` lebih awal di
setiap kegagalan, setiap `return` mengulang pembersihan untuk semua
yang sudah dibuka sejauh itu. Ini fungsi yang menyalin file, ditulis
dengan cara itu:

```c
bool copy_file(const char *from, const char *to) {
    FILE *in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        return false;
    }
    FILE *out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        fclose(in);
        return false;
    }

    char line[100] = "";
    while (fgets(line, sizeof line, in) != NULL) {
        if (fprintf(out, "%s", line) < 0) {
            fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
            fclose(out);
            fclose(in);
            return false;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        fclose(out);
        fclose(in);
        return false;
    }
    if (fclose(out) == EOF) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        fclose(in);
        return false;
    }
    fclose(in);
    return true;
}
```

Fungsi itu benar, dan punya lima `return`, masing-masing dengan daftar
`fclose`-nya sendiri. Tambahkan sumber daya ketiga, buffer dari
`malloc`, dan setiap daftar bertambah panjang; lupakan satu entri, dan
fungsinya bocor tepat di jalur yang jarang dicapai test.

Jawaban yang biasa di C adalah **satu jalan keluar**: setiap kegagalan
melompat ke satu tempat di akhir fungsi, yang membereskan apa pun yang
ada lalu return. Lompatannya adalah `goto`. `goto label;` melanjutkan
program di baris `label:` dalam fungsi yang sama. Ini
`exercises/38/06-cleanup.c`:

```c
// Chapter 38 example: cleaning up on error with one exit path. copy_file
// opens two files; whichever step fails, it jumps to cleanup, which
// closes what was opened. Like cp, the program prints nothing when it
// works; the exit status says it did.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/38/06-cleanup.c
// Run:     ./copy FROM TO

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Copies the file from to the file to. Returns false after printing a
// message to stderr when a step fails.
bool copy_file(const char *from, const char *to) {
    bool ok = false;
    FILE *in = NULL;
    FILE *out = NULL;
    char line[100] = "";

    in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        if (fprintf(out, "%s", line) < 0) {
            fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
            goto cleanup;
        }
    }
    if (ferror(in)) {                   // fgets stopped on an error, not the end
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    if (out != NULL && fclose(out) == EOF) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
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
    if (!copy_file(argv[1], argv[2])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
./copy exercises/38/06-cleanup.c copy.txt
echo $?
```

Output:

    0

```bash
./copy notes.txt copy.txt
```

Output:

    copy: notes.txt: No such file or directory

```bash
./copy exercises/38/06-cleanup.c /dev/full
```

Output:

    copy: /dev/full: No space left on device

```bash
./copy exercises/38 copy.txt
```

Output:

    copy: exercises/38: Is a directory

Cara kerjanya:

- **Semua dimulai kosong.** `in` dan `out` bernilai `NULL`, dan `ok`
  bernilai `false`. Semua variabel dideklarasikan sebelum `goto`
  pertama, jadi lompatannya tidak pernah melewati deklarasi.
- **Setiap kegagalan mencetak pesannya dan melompat ke `cleanup`.**
  Hanya baris `ok = true;`, yang dicapai ketika setiap langkah
  berhasil, yang mengubah hasilnya.
- **`cleanup:` membebaskan apa yang ada.** Pointer `NULL` berarti
  langkah itu tidak pernah terjadi, jadi dilewati. Pembersihannya juga
  berjalan saat berhasil: hanya ada satu jalan keluar dari fungsi, dan
  setiap jalur melewatinya.
- **`fclose(out)` tetap diperiksa.** Kalau gagal, salinannya tidak
  lengkap, dan `ok` menjadi `false` bahkan setelah loop yang berhasil.
- **`ferror(in)`** mengatakan kenapa `fgets` me-return `NULL` (Bab 36):
  akhir file, atau error saat membaca. Di Linux sebuah folder bisa
  dibuka, tapi membacanya gagal dengan "Is a directory", yang
  ditunjukkan oleh jalan terakhir. `count-lines` dari Bab 37
  melaporkan 0 baris dan berhasil untuk sebuah folder, karena ia tidak
  bertanya.
- **Diam saat berhasil.** `copy` tidak mencetak apa-apa kalau
  berhasil, seperti `cp`; exit status yang mengatakan bahwa ia
  berhasil.

`goto` punya nama buruk, dari program lama yang melompat bolak-balik
sampai tidak ada yang bisa mengikutinya. Kalau dipakai seperti ini,
hanya ke depan, hanya ke pembersihan di akhir fungsi yang sama, ia
adalah pola yang umum di kode C yang harus bisa diandalkan; kernel
Linux penuh dengan pola ini. Aturan yang dipegang buku ini:

- lompat hanya ke depan, ke label di dekat akhir fungsi yang sama;
- satu atau dua label per fungsi, dinamai menurut apa yang mengikutinya
  (`cleanup`);
- atur setiap sumber daya ke nilai "kosong" (`NULL`, `list_init`)
  sebelum `goto` pertama;
- kode pembersihannya menangani kedua kasus: sumber daya ada, sumber
  daya tidak ada.

Untuk fungsi dengan satu sumber daya, `return` lebih awal dengan satu
`fclose` sudah jelas dan tidak masalah. Pakai label pembersihan kalau
ada dua atau lebih.

::: try-this
Tambahkan sumber daya ketiga ke `copy_file` di
`exercises/38/06-cleanup.c`: jadikan `line` blok 100 byte dari
`malloc`, bukan array. Apa yang harus berubah di kode sebelum
`cleanup:`, dan apa sesudahnya? Bandingkan dengan apa yang akan berubah
di versi dengan lima `return`.
:::

## Kesalahan di program: `assert`

Semua yang di atas tentang kegagalan yang datang dari luar: input,
file, sistem. Program harus menanganinya, setiap kali, di build yang
dijalankan pengguna. Jenis masalah yang lain adalah **kesalahan di
program itu sendiri**: fungsi yang dipanggil dengan argumen yang
seharusnya tidak pernah dikirim oleh kodenya sendiri. `average` tanpa
nilai, `stack_pop` pada stack `NULL`, indeks melewati akhir karena
suatu loop salah hitung.

Untuk itu, C punya `assert` dari `<assert.h>`. `assert(kondisi);`
tidak melakukan apa-apa kalau kondisinya benar. Kalau salah, ia
mencetak file, baris, fungsi dan kondisinya, lalu menghentikan program
dengan `abort`. Ini `exercises/38/07-assert.c`:

```c
// Chapter 38 example: assert for mistakes in the program itself. Calling
// average with no values is a bug in the calling code, not bad input, so
// average checks it with assert. The second call in main is that bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o assert exercises/38/07-assert.c
// Run:     ./assert

#include <assert.h>
#include <stddef.h>
#include <stdio.h>

// Returns the average of the count values. count must not be 0.
double average(const int *values, size_t count) {
    assert(values != NULL);
    assert(count > 0);

    int sum = 0;
    for (size_t i = 0; i < count; i++) {
        sum += values[i];
    }
    return (double) sum / count;
}

int main(void) {
    const int scores[4] = {70, 85, 90, 64};
    printf("Average of 4: %.2f\n", average(scores, 4));
    printf("Average of 0: %.2f\n", average(scores, 0));     // the bug
    return 0;
}
```

```bash
./assert
```

Output:

    Average of 4: 77.25
    assert: exercises/38/07-assert.c:14: average: Assertion `count > 0' failed.
    Aborted (core dumped)

```bash
echo $?
```

Output:

    134

Pesannya menyebut kondisi yang gagal dan di mana, yaitu tempat untuk
mulai mencari. Program berhenti tepat saat kesalahan terjadi, bukan
tiga fungsi kemudian dengan angka yang salah. 134 adalah status
program yang dihentikan oleh `abort`.

### `assert` atau pemeriksaan?

| Situasi | Pakai |
|---|---|
| Pengguna mengetik `abc` di tempat angka | pemeriksaan dan pesan |
| File tidak ada, disk penuh | pemeriksaan dan pesan |
| `malloc` me-return `NULL` | pemeriksaan: memori memang bisa habis |
| `average` dipanggil dengan 0 nilai oleh kodemu sendiri | `assert` |
| Parameter pointer yang tidak boleh `NULL` | `assert` |
| `switch` yang seharusnya mencakup semua kasus sampai di akhir | `assert` |

Pertanyaan yang perlu diajukan: **bisakah ini terjadi kalau program
tidak punya bug?** Kalau bisa, itu error yang harus ditangani. Kalau
hanya bisa terjadi karena bug, itu kesalahan yang di-`assert`.
Pengguna tidak boleh melihat `Assertion failed` karena sesuatu yang
diketiknya.

Ini juga menjawab error mana yang perlu diperiksa sebuah fungsi,
pertanyaan yang dibiarkan terbuka oleh Bab 35. Fungsi memeriksa apa
yang bisa salah selama ia berjalan (memori, file, isi teks yang
diterimanya), dan melaporkannya. Ia mempercayai apa yang menurut
header-nya wajib dikirim pemanggil: `stack_push` tidak memeriksa stack
`NULL`, karena mengirimnya adalah bug di pemanggil. Aturan seperti itu
bisa ditulis di komentar header dan, kalau mau, dijaga dengan
`assert`, tapi tidak ditangani.

### `NDEBUG`

Kalau nama `NDEBUG` didefinisikan, setiap `assert` dihapus dari
program sebelum di-compile: tidak ada biayanya dan tidak memeriksa
apa-apa. `-DNDEBUG` di baris perintah mendefinisikannya:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -DNDEBUG -o assert exercises/38/07-assert.c
./assert
```

Output:

    Average of 4: 77.25
    Average of 0: -nan

Tanpa `assert`, `average` membagi 0 dengan 0 dan mencetak `-nan`,
"not a number". Build rilis banyak program dibuat dengan `-DNDEBUG`,
dan itu punya dua akibat:

- **Jangan pernah memakai `assert` untuk error.** Pemeriksaannya akan
  hilang tepat di build yang dijalankan pengguna.
- **Jangan pernah menaruh pekerjaan di dalam `assert`.**
  `assert(parse_int(line, &n));` memanggil `parse_int` hanya kalau
  `NDEBUG` tidak didefinisikan; dengan `NDEBUG`, `n` tidak pernah
  diisi. Soal PR 4 punya bug ini. Program test di Bab 35 menaruh
  pemanggilan seperti `stack_push` di dalam `assert`, yang berjalan
  karena test tidak di-compile dengan `-DNDEBUG`; Bab 39 membuat
  pemeriksa test yang tidak bergantung pada hal itu.

Buku ini tidak memakai `-DNDEBUG` untuk contoh-contohnya, jadi setiap
`assert` tetap aktif.

## Daftar periksa

Untuk setiap fungsi yang kamu tulis yang bisa gagal:

1. Tentukan cara ia melaporkan kegagalan: `bool` dan pointer, `NULL`,
   atau enum kalau pemanggil perlu tahu kegagalan yang mana.
2. Tulis itu di komentar di atasnya, beserta apa yang terjadi pada
   argumen pointer saat gagal.
3. Periksa setiap pemanggilan di dalamnya yang bisa gagal.
4. Bereskan di setiap jalur: `return` lebih awal untuk satu sumber
   daya, satu jalan keluar dengan `goto cleanup` untuk lebih.

Dan untuk setiap program:

1. Pesan ke `stderr`, dalam bentuk `program: apa yang gagal: alasan`.
2. `EXIT_FAILURE` kalau ia tidak menyelesaikan tugasnya.
3. Angka dari teks lewat `parse_int`.
4. `assert` hanya untuk kesalahan di program.

## PR

File PR ada di `exercises/38/homework/`. Setiap starter bisa
di-compile dan dijalankan. `scores.txt` dan `bad-scores.txt` di sana
adalah input untuk Soal 2 dan 3.

::: homework
### Soal 1 — Membaca dalam rentang, dengan pemeriksaan

Buka `exercises/38/homework/01-read-in-range.c`. `read_in_range`
adalah yang dari Bab 26, yang membaca dengan `sscanf` dan menganggap
`7abc` sebagai 7. Ubah supaya memakai `parse_int`, sehingga hanya
baris yang berupa satu bilangan bulat dari `low` sampai `high` yang
dihitung:

    Month (1 to 12): 7abc
    Enter a whole number from 1 to 12: 4.5
    Enter a whole number from 1 to 12: 13
    Enter a whole number from 1 to 12: 4
    Day (1 to 31):  31
    Month 4, day 31

### Soal 2 — Periksa setiap pemanggilan

Buka `exercises/38/homework/02-number-lines.c`. Program ini menyalin
file dengan nomor baris di depan setiap baris, dan tidak memeriksa
satu pun pemanggilannya. Tambahkan pemeriksaan pada setiap pemanggilan
yang bisa gagal, dengan pesan `number-lines: FILE: alasan` di
`stderr`, dan `EXIT_FAILURE`:

```bash
./number-lines exercises/38/homework/scores.txt numbered.txt
./number-lines missing.txt numbered.txt
```

Output:

    number-lines: missing.txt: No such file or directory

```bash
./number-lines exercises/38/homework/scores.txt /dev/full
```

Output:

    number-lines: /dev/full: No space left on device

### Soal 3 — Statistik nilai

Buka `exercises/38/homework/03-score-stats.c`. Tulis `print_stats`:
baca satu bilangan bulat per baris dari file dengan `parse_int`,
simpan di `int_list`, dan cetak dalam urutan beserta rata-ratanya.
Baris yang salah menghentikannya dengan nama file dan nomor baris.
File dan list-nya sama-sama perlu dibereskan di setiap jalur; pakai
`goto cleanup`:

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

### Soal 4 — Assert atau pemeriksaan?

Buka `exercises/38/homework/04-grades.c`. Program ini memakai `assert`
untuk input yang salah dan juga untuk kesalahan di program. Jalankan,
lalu build dengan `-DNDEBUG` dan jalankan lagi dengan input yang sama.
Lalu perbaiki: baris yang salah mendapat pesan dan program berlanjut,
dan exit status-nya `EXIT_FAILURE` kalau ada baris yang salah:

```bash
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    95 A
    71 C
    grades: line 3: not a score from 0 to 100: [abc]
    grades: line 4: not a score from 0 to 100: [150]
    58 F

### Tantangan — Kalkulator yang tidak bisa dikelabui

Buka `exercises/38/homework/05-calc.c`. `calc` menerima angka, operator
(`+ - x /`) dan angka sebagai argumen, lalu mencetak hasilnya. Setiap
kegagalan mendapat pesannya sendiri dan `EXIT_FAILURE`: angka yang
salah, operator yang tidak dikenal, pembagian dengan nol, dan hasil
yang tidak muat di `int`:

```bash
./calc 6 x 7
```

Output:

    42

```bash
./calc 12 % 5
```

Output:

    calc: unknown operator: %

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
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](38-handling-errors-solutions.html).
