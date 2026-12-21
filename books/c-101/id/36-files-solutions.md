# 36. File — Solusi PR

File solusi `.c` ada di `exercises/36/homework/solutions/`.

## Soal 1 — File daftar belanja

**Soal.** Tulis daftar ke file, satu item bernomor per baris.

**Cara berpikir.** Setiap pekerjaan file punya tiga langkah yang sama:
buka dan cek, baca atau tulis, tutup. Untuk menulis, penutupan juga
dicek, karena baris-baris terakhir yang di-buffer ditulis di sana.
Nomornya mulai dari 1 sementara indeksnya mulai dari 0, jadi setiap
baris mencetak `i + 1`, sebuah `size_t`, dengan `%zu`.

**Solusi yang dikerjakan.**

```c
// Homework 36, problem 1 -- solution.
//
// save_list follows the three steps of every file job: open and check
// for NULL, write, close and check. The numbers start at 1, so each
// line prints i + 1. perror names the file, so the message says which
// path failed and why.

#include <stdbool.h>
#include <stdio.h>

// Prints every line of path. Returns false when it cannot be opened.
bool print_file(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }
    char line[100] = "";
    while (fgets(line, sizeof line, in) != NULL) {
        fputs(line, stdout);
    }
    fclose(in);
    return true;
}

// Writes the items to path as a numbered list. Returns false when the
// file cannot be written.
bool save_list(const char *path, const char *const items[], size_t count) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        fprintf(out, "%zu. %s\n", i + 1, items[i]);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    const char *path = "shopping.txt";
    const char *items[4] = {"rice", "eggs", "cooking oil", "bananas"};

    if (!save_list(path, items, 4)) {
        fprintf(stderr, "Could not save the list.\n");
        return 1;
    }
    printf("Saved 4 items to %s.\n", path);

    if (!print_file(path)) {
        return 1;
    }
    return 0;
}
```

    Saved 4 items to shopping.txt.
    1. rice
    2. eggs
    3. cooking oil
    4. bananas

Dengan `"no-such-folder/shopping.txt"`, `fopen` gagal, dan kedua
pesannya pergi ke `stderr`:

    no-such-folder/shopping.txt: No such file or directory
    Could not save the list.

`perror` di `save_list` mengatakan apa yang salah; pesan di `main`
mengatakan apa artinya bagi program.

**Kesalahan umum.**

- Menulis dengan `fputs(items[i], out)` tanpa nomor atau `'\n'`.
  `fputs` tidak menambah apa-apa, jadi seluruh daftar berakhir di satu
  baris.
- Memakai `"a"` dan bukan `"w"`. Setiap kali jalan lalu menambah empat
  baris lagi ke file.
- Lupa `fclose`. Di sini library menutup file saat `main` return, jadi
  output-nya terlihat benar, tapi `print_file` jalan sebelum itu: ia
  membuka file saat baris-barisnya mungkin masih di buffer.

## Soal 2 — Baris terpanjang

**Soal.** Cari nomor dan teks baris terpanjang di sebuah file.

**Cara berpikir.** Ini loop "terbaik sejauh ini" dari Bab 20 atas
baris-baris sebuah file. Fungsinya perlu mengingat tiga hal: nomor
baris terbaik, panjangnya dan teksnya. Teksnya harus disalin, karena
`line` ditimpa oleh `fgets` berikutnya. Panjangnya diukur sesudah
akhir baris dibuang, jadi `'\n'` atau `'\r'` tidak ikut dihitung. `>`
dan bukan `>=` mempertahankan yang pertama dari beberapa baris yang
sama panjang.

**Solusi yang dikerjakan.**

```c
// Homework 36, problem 2 -- solution.
//
// The loop of Chapter 18 on a file, with a "longest so far" as in
// Chapter 20. The comparison is >, not >=, so the first of several
// equally long lines stays. The line is copied with snprintf, because
// line is overwritten by the next fgets.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Finds the longest line of path. Stores its number (from 1) in number
// and a copy of it in longest. Returns false when path cannot be opened.
bool longest_line(const char *path, int *number, char *longest, size_t size) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }

    char line[100] = "";
    int current = 0;
    size_t best_length = 0;
    *number = 0;
    longest[0] = '\0';
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        current++;
        size_t length = strlen(line);
        if (*number == 0 || length > best_length) {
            *number = current;
            best_length = length;
            snprintf(longest, size, "%s", line);
        }
    }

    fclose(in);
    return true;
}

int main(void) {
    const char *paths[2] = {"exercises/36/poem.txt", "missing.txt"};

    for (size_t i = 0; i < 2; i++) {
        int number = 0;
        char longest[100] = "";
        if (longest_line(paths[i], &number, longest, sizeof longest)) {
            printf("Line %d is the longest (%zu characters): %s\n",
                   number, strlen(longest), longest);
        }
    }
    return 0;
}
```

    Line 5 is the longest (28 characters): small rivers down the glass.
    missing.txt: No such file or directory

`*number == 0` hanya benar untuk baris pertama, jadi baris pertama
selalu diambil sebagai yang terbaik sejauh ini, bahkan kalau kosong.
Untuk file kosong, loop-nya tidak pernah jalan, dan hasilnya baris 0
dengan teks kosong.

**Kesalahan umum.**

- Menyimpan pointer ke `line` dan bukan menyalinnya. Sesudah loop,
  `line` berisi baris terakhir yang dibaca, dan itulah yang tercetak.
- Mengukur sebelum akhir baris dibuang. Setiap panjang jadi lebih satu,
  dan dengan akhir baris Windows lebih dua.
- Return tanpa `fclose` saat sebuah pengecekan di dalam loop gagal.
  Setiap jalan keluar dari fungsi yang membuka file harus menutupnya.

## Soal 3 — Daftar nilai yang mengingat

**Soal.** Muat `struct int_list` dari file, dan simpan kembali.

**Cara berpikir.** `list_load` punya tiga macam hasil. File-nya
terbuka: baca setiap baris. File-nya tidak ada: itu jalan pertama, dan
daftarnya tetap kosong. Selain itu (tidak ada izin, folder dengan nama
itu): error sungguhan. `errno` membedakan yang kedua dari yang ketiga:
`ENOENT` berarti "no such file or directory". Ia harus dibaca tepat
sesudah `fopen` gagal, sebelum pemanggilan lain. Di dalam loop, setiap
baris harus berisi angka; baris yang tidak berisi angka adalah error
dengan nomor baris, dan file ditutup sebelum fungsi return.
`list_save` mengganti seluruh file dengan `"w"`: daftar di memori
sudah berisi nilai-nilai lama dan yang baru.

**Solusi yang dikerjakan.**

```c
// Homework 36, problem 3 -- solution.
//
// list_load tells a missing file apart from other errors with errno:
// ENOENT means "no such file or directory", which for this program only
// means that no score was saved yet. errno is read right after fopen,
// before any other call can change it. Every line must hold a number;
// sscanf checks it, and the line number goes into the message. The
// file is closed on every path out of the loop. list_save writes with
// "w", so the old file is replaced by the whole list.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        int *bigger = realloc(list->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->data = bigger;
        list->capacity = new_capacity;
    }
    list->data[list->count] = value;
    list->count++;
    return true;
}

void list_print(const struct int_list *list) {
    printf("[");
    for (size_t i = 0; i < list->count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", list->data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", list->count, list->capacity);
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

// Appends the numbers in path to list. A missing file adds nothing.
// Returns false on any other problem.
bool list_load(struct int_list *list, const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        if (errno == ENOENT) {
            return true;        // nothing saved yet
        }
        perror(path);
        return false;
    }

    char line[50] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        int value = 0;
        if (sscanf(line, "%d", &value) != 1) {
            fprintf(stderr, "%s:%d: not a number: %s\n", path, number, line);
            fclose(in);
            return false;
        }
        if (!list_append(list, value)) {
            fprintf(stderr, "Not enough memory.\n");
            fclose(in);
            return false;
        }
    }

    fclose(in);
    return true;
}

// Writes the numbers in list to path, one per line. Returns false when
// the file cannot be written.
bool list_save(const struct int_list *list, const char *path) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < list->count; i++) {
        fprintf(out, "%d\n", list->data[i]);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    const char *path = "score-list.txt";
    struct int_list scores;
    list_init(&scores);

    if (!list_load(&scores, path)) {
        list_free(&scores);
        return 1;
    }

    char line[50] = "";
    int score = 0;
    printf("New score: ");
    if (fgets(line, sizeof line, stdin) == NULL || sscanf(line, "%d", &score) != 1) {
        fprintf(stderr, "\nNo score given; nothing saved.\n");
        list_free(&scores);
        return 1;
    }
    if (!list_append(&scores, score)) {
        fprintf(stderr, "Not enough memory.\n");
        list_free(&scores);
        return 1;
    }
    if (!list_save(&scores, path)) {
        list_free(&scores);
        return 1;
    }

    long long total = 0;
    for (size_t i = 0; i < scores.count; i++) {
        total += scores.data[i];
    }
    printf("Scores: ");
    list_print(&scores);
    printf("Average: %.1f\n", (double) total / (double) scores.count);

    list_free(&scores);
    return 0;
}
```

Tiga kali jalan, lalu file yang berisi sebuah kata:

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

```bash
./scores
```

Output:

    New score: 71
    Scores: [80, 92, 71] (3 used, capacity 4)
    Average: 81.0

```bash
cat score-list.txt
```

Output:

    80
    92
    71

```bash
echo abc > score-list.txt
./scores
```

Output:

    score-list.txt:1: not a number: abc

`echo abc > score-list.txt` mengganti file-nya dengan satu baris,
`abc`. Program berhenti sebelum meminta nilai, jadi file yang salah
tidak ditimpa dengan daftar yang kehilangan nilai-nilai lamanya.

**Kesalahan umum.**

- Menganggap setiap kegagalan `fopen` sebagai "belum ada file". Kalau
  `score-list.txt` tidak bisa dibaca karena alasan lain, program mulai
  dengan daftar kosong dan `list_save` lalu mengganti nilai-nilai yang
  lama.
- Memanggil `perror` atau `printf` sebelum mengetes `errno == ENOENT`.
  Pemanggilan itu bisa mengubah `errno`.
- Membuka dengan `"a"` di `list_save`. File-nya lalu berisi
  nilai-nilai lama dua kali, karena daftarnya sudah memuatnya.
- Return `false` dari dalam loop tanpa `fclose(in)`.

## Soal 4 — Nilai dengan baris yang salah

**Soal.** Baca record `name|score`, lewati dan laporkan yang salah.

**Cara berpikir.** Setiap baris adalah satu pemanggilan `sscanf` dan
beberapa pengecekan. Aturan baris yang benar: nama paling sedikit satu
karakter yang bukan `|`, sebuah `|`, bilangan bulat dari 0 sampai 100,
dan tidak ada apa-apa sesudahnya. `%19[^|]` dan `%d` menangani tiga
yang pertama; rentangnya adalah `if` sesudah `sscanf`. "Tidak ada
apa-apa sesudahnya" butuh trik: `" %c"` di akhir format melewati spasi
lalu membaca satu karakter lagi. Di baris yang benar tidak ada, jadi
`sscanf` mengembalikan 2; kalau ada apa pun sesudah angkanya, ia
mengembalikan 3.

**Solusi yang dikerjakan.**

```c
// Homework 36, problem 4 -- solution.
//
// Each line is read with fgets and checked by one sscanf call. The
// format "%19[^|]|%d %c" asks for a name of up to 19 characters that
// are not '|', a '|', a number, and then, after any spaces, one more
// character. A good line stops after the number, so sscanf returns 2.
// "Sari|95 points" returns 3, because 'p' was read; "Mei|" returns 1,
// because no number follows; "|77" returns 0, because %[ needs at least
// one character. The range is checked after sscanf succeeded. Bad
// lines go to stderr, so the results on stdout stay clean.

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *path = "exercises/36/homework/grades.txt";
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return 1;
    }

    char line[100] = "";
    int number = 0;
    int count = 0;
    long long total = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;

        char name[20] = "";
        int score = 0;
        char extra = '\0';
        if (sscanf(line, "%19[^|]|%d %c", name, &score, &extra) != 2
                || score < 0 || score > 100) {
            fprintf(stderr, "%s:%d: skipped: %s\n", path, number, line);
            continue;
        }
        printf("%-8s %3d\n", name, score);
        count++;
        total += score;
    }
    fclose(in);

    if (count > 0) {
        printf("%d grades, average %.1f\n", count, (double) total / count);
    } else {
        printf("No grades.\n");
    }
    return 0;
}
```

Di terminal:

    Ana       82
    Budi      75
    exercises/36/homework/grades.txt:3: skipped: Keiko 91
    exercises/36/homework/grades.txt:4: skipped: Mei|
    Rina      68
    exercises/36/homework/grades.txt:6: skipped: |77
    exercises/36/homework/grades.txt:7: skipped: Dewi|abc
    Tono      88
    exercises/36/homework/grades.txt:9: skipped: Sari|95 points
    exercises/36/homework/grades.txt:10: skipped: Joko|105
    Lina      90
    5 grades, average 80.6

Dan dengan `stderr` dibuang:

```bash
./grades 2> /dev/null
```

Output:

    Ana       82
    Budi      75
    Rina      68
    Tono      88
    Lina      90
    5 grades, average 80.6

Apa yang dikembalikan `sscanf` untuk setiap baris yang salah:

| Baris | Hasil | Kenapa |
|---|---|---|
| `Keiko 91` | 1 | `%[^\|]` membaca seluruh baris; tidak ada `\|` sesudahnya |
| `Mei\|` | 1 | tidak ada apa-apa untuk `%d` |
| `\|77` | 0 | `%[` butuh paling sedikit satu karakter |
| `Dewi\|abc` | 1 | `%d` gagal di `a` |
| `Sari\|95 points` | 3 | `%c` membaca `p` |
| `Joko\|105` | 2 | `sscanf` puas; pengecekan rentang yang gagal |

**Kesalahan umum.**

- `%s|%d` dan bukan `%19[^|]|%d`. `%s` berhenti di spasi, bukan di `|`,
  jadi `Ana|82` terbaca sebagai satu kata dan `|` di format tidak
  pernah cocok.
- `%19[^|]` tanpa lebar. Nama yang lebih dari 19 karakter lalu menulis
  melewati akhir `name`.
- Mencetak baris yang salah dengan `printf`. Dengan `2> /dev/null` atau
  `>`, laporannya lalu bercampur dengan hasilnya.
- Membagi dengan `count` saat nilainya 0. Kalau semua baris salah, itu
  pembagian dengan nol; dengan `double` ia mencetak `nan` atau `inf`,
  dengan `int` ia menghentikan program.

## Tantangan — Memberi nomor baris

**Soal.** Salin file dengan nomor di depan setiap baris, dengan baris
sepanjang apa pun.

**Cara berpikir.** `read_line` dari Bab 29 membaca dengan
`getchar()`, yang sama dengan `fgetc(stdin)`. Beri ia parameter
`FILE *in` dan panggil `fgetc(in)`, dan ia membaca stream apa pun.
Untuk membuang `'\r'`, cek karakter terakhir sesudah loop: kalau
barisnya berakhir dengan `"\r\n"`, `'\n'` menghentikan loop dan `'\r'`
adalah karakter terakhir yang tersimpan.

`main` punya dua file. Buka input dulu; kalau output lalu gagal, input
sudah terbuka dan harus ditutup sebelum `return 1`. Setiap baris dari
`read_line` adalah blok heap, jadi ia dibebaskan sesudah ditulis.

**Solusi yang dikerjakan.**

```c
// Homework 36, challenge -- solution.
//
// read_line takes the stream as a parameter, so the same function reads
// stdin or any opened file: getchar() becomes fgetc(in). After the loop
// a '\r' left at the end (a Windows line ending) is removed. main opens
// the input first; if the output then fails, the input is closed before
// return 1. Each line is freed right after it is written. fclose of the
// output is checked, because that is where the last buffered lines are
// written.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Returns the next line from in without its "\n" or "\r\n", in a new
// block the caller must free. Returns NULL at the end of input (when no
// character was read) and when memory runs out.
char *read_line(FILE *in) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = fgetc(in);
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    if (length > 0 && text[length - 1] == '\r') {
        length--;
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    const char *in_path = "exercises/36/poem.txt";
    const char *out_path = "poem-numbered.txt";

    FILE *in = fopen(in_path, "r");
    if (in == NULL) {
        perror(in_path);
        return 1;
    }
    FILE *out = fopen(out_path, "w");
    if (out == NULL) {
        perror(out_path);
        fclose(in);
        return 1;
    }

    int number = 0;
    while (true) {
        char *line = read_line(in);
        if (line == NULL) {
            break;
        }
        number++;
        fprintf(out, "%3d  %s\n", number, line);
        free(line);
    }

    fclose(in);
    if (fclose(out) == EOF) {
        perror(out_path);
        return 1;
    }
    printf("Wrote %d lines to %s.\n", number, out_path);
    return 0;
}
```

Output:

    Wrote 9 lines to poem-numbered.txt.

```bash
cat poem-numbered.txt
```

Output:

      1  Rain on the tin roof,
      2  a kettle starts to sing,
      3  the cat goes to the window
      4  to watch the water bring
      5  small rivers down the glass.
      6  
      7  By noon the street is dry,
      8  and only the puddles keep
      9  a small piece of the sky.

Di-compile dengan `-g -fsanitize=address`, jalannya berakhir tanpa
laporan, juga dengan `out_path` di folder yang tidak ada.

- **`length > 0 &&`** didahulukan, jadi baris kosong tidak pernah
  membaca `text[-1]`.
- **`read_line` tidak bisa membedakan akhir file dari kegagalan
  memori**: keduanya mengembalikan `NULL`. Di sini loop-nya lalu
  berhenti, dan program melaporkan baris yang lebih sedikit. Bab 38
  membahas cara membedakan kasus seperti itu.

**Kesalahan umum.**

- Return sesudah `fopen` output gagal tanpa `fclose(in)`.
  AddressSanitizer tidak melaporkannya: file yang terbuka bukan memori
  yang ia lacak. Hanya membaca kodenya yang menemukannya.
- Menyisakan satu `getchar()` di `read_line`. Program lalu menunggu
  keyboard untuk karakter pertama.
- Lupa `free(line)` di loop. LeakSanitizer melaporkan satu leak per
  baris.

## Selesai?

Sekarang kamu bisa membuka file untuk dibaca, ditulis dan ditambah,
mengecek setiap `fopen` dan melaporkan kegagalan dengan `perror` di
`stderr`, membaca file baris per baris atau sekaligus, membuang akhir
baris Windows, menyimpan dan memuat record dengan `fprintf` dan
`fgets` ditambah `sscanf`, dan kamu tahu kenapa file harus ditutup.
Bab berikutnya,
[Argumen baris perintah](37-command-line-arguments.html), membiarkan
pengguna menyebut file-file itu saat menjalankan program.
