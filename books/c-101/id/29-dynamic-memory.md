# 29. Memori dinamis

Setiap array sejauh ini ditulis ukurannya di program: `int scores[8]`,
`char line[50]`. Ukurannya harus dipilih sebelum program berjalan,
cukup besar untuk kasus terburuk dan terbuang di kasus biasa. Dan
fungsi tidak bisa menyerahkan array atau string yang dibuatnya, karena
variabel lokalnya berakhir saat fungsi kembali (Bab 24 dan 26).

Bab ini mengambil memori saat program berjalan, dengan ukuran yang
tepat dibutuhkan, dan menyimpannya selama program mau:

1. Tempat variabel tinggal: stack dan heap.
2. `malloc`, `calloc` dan `free`.
3. Membesarkan blok dengan `realloc`, dan daftar yang bertambah seiring
   nilai masuk.
4. Fungsi yang mengembalikan memori, dan siapa yang harus
   membebaskannya.
5. Menyalin string, dan membaca baris sepanjang apa pun.
6. Kesalahan yang datang bersama semua ini, berikut namanya.

Contoh-contohnya ada di `exercises/29/`.

## Stack dan heap

Model sederhana sudah cukup untuk memakai memori dengan baik. Program C
yang berjalan menyimpan datanya di dua tempat utama:

- **Stack** menyimpan variabel lokal dan parameter dari fungsi-fungsi
  yang sedang berjalan. Sebuah panggilan mendapat tempatnya saat mulai,
  dan tempat itu diambil kembali otomatis saat fungsinya kembali. Itu
  sebabnya alamat variabel lokal tidak berguna lagi sesudah return
  (Bab 26). Stack itu kecil: 8 MB secara default di Ubuntu, dipakai
  bersama oleh semua panggilan. Rekursi yang dalam kehabisan stack
  (Bab 21), begitu juga array lokal berisi jutaan elemen.
- **Heap** adalah kumpulan memori besar yang diminta program dengan
  sebuah pemanggilan fungsi dan dikembalikan dengan pemanggilan lain.
  Blok dari heap tidak punya nama, hanya alamat, dan ia tetap ada sampai
  program mengembalikannya, berapa pun fungsi yang kembali di antaranya.

| | Stack | Heap |
|---|---|---|
| Diambil dengan | mendeklarasikan variabel lokal | `malloc`, `calloc`, `realloc` |
| Dikembalikan | otomatis, saat fungsinya kembali | dengan `free` |
| Ukuran | tetap saat program ditulis | dipilih saat program jalan |
| Hidup | sampai fungsinya kembali | sampai `free` |

String literal dan variabel global tinggal di tempat ketiga, yang ada
selama program ada. Buku ini tidak butuh rincian lebih dari itu.

## `malloc` dan `free`

`malloc(size)`, dari `<stdlib.h>`, meminta blok sebesar `size` byte dan
mengembalikan alamat byte pertamanya, atau `NULL` kalau memorinya tidak
cukup. `free(pointer)` mengembalikan bloknya. Ini
`exercises/29/01-malloc.c`, yang menyimpan sebanyak pembacaan yang
diminta pengguna:

```c
// Chapter 29 example: an array whose size is known only when the
// program runs, taken from the heap with malloc and given back with free.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o malloc exercises/29/01-malloc.c
// Run:     ./malloc

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int count = 0;

    printf("How many readings? ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d", &count) != 1 || count < 1) {
        puts("Need a whole number of at least 1.");
        return 1;
    }

    int *readings = malloc(count * sizeof *readings);
    if (readings == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    int total = 0;
    for (int i = 0; i < count; i++) {
        printf("Reading %d: ", i + 1);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            free(readings);
            return 1;
        }
        readings[i] = atoi(line);
        total += readings[i];
    }

    double average = (double) total / count;
    printf("Average: %.1f\nAbove average:", average);
    for (int i = 0; i < count; i++) {
        if (readings[i] > average) {
            printf(" %d", readings[i]);
        }
    }
    printf("\n");

    free(readings);
    return 0;
}
```

Satu kali jalan:

    How many readings? 5
    Reading 1: 18
    Reading 2: 22
    Reading 3: 19
    Reading 4: 25
    Reading 5: 21
    Average: 21.0
    Above average: 22 25

Baris-baris yang penting:

```c
int *readings = malloc(count * sizeof *readings);
```

- **Ukurannya dalam byte**: jumlah elemen dikali ukuran satu elemen.
  `sizeof *readings` adalah ukuran yang ditunjuk `readings`, sebuah
  `int`. Artinya sama dengan `sizeof(int)`, tapi tetap benar kalau tipe
  `readings` diubah nanti. `sizeof` tidak menghitung operand-nya, jadi
  `*readings` tidak pernah dibaca; hanya tipenya yang dipakai. Tanda
  kurung yang ditulis buku ini sesudah `sizeof` diperlukan untuk nama
  tipe, bukan untuk ekspresi, jadi `sizeof *readings` adalah cara biasa
  menulisnya.
- **Hasilnya `void *`**, alamat tanpa tipe. Di C ia berubah menjadi
  `int *` tanpa cast.
- **Bloknya dipakai seperti array**: `readings[i]` adalah
  `*(readings + i)` (Bab 27). Ia tidak punya nama dan tidak punya
  `sizeof` sendiri: `sizeof(readings)` adalah 8, ukuran pointer-nya.
  Program menyimpan jumlahnya sendiri.

```c
if (readings == NULL) {
```

- **Selalu periksa `NULL`.** `malloc` mengembalikan `NULL` kalau tidak
  bisa memberi memorinya, dan memakai `NULL` itu sebagai array membuat
  program crash. Di komputer desktop ini jarang, tapi terjadi dengan
  ukuran yang sangat besar, misalnya dari perhitungan yang salah, dan
  pemeriksaannya hanya satu baris.

```c
free(readings);
```

- **Setiap blok dibebaskan sekali**, ketika program tidak
  membutuhkannya lagi. Setiap jalan keluar program sesudah `malloc`
  membebaskannya, termasuk `return 1;` di akhir input di dalam loop
  pembacaan. Ketika program berakhir, sistem operasi tetap mengambil
  kembali semua memorinya, tapi program yang berjalan lama, atau fungsi
  yang dipanggil berkali-kali, harus mengembalikan apa yang diambilnya.
  Membebaskan semuanya adalah kebiasaan yang menjaga keduanya tetap
  benar.

Memori yang dikembalikan `malloc` **tidak diinisialisasi**: isinya apa
saja yang ada di sana sebelumnya, seperti variabel lokal yang tidak
diinisialisasi (Bab 11). Program ini menulis setiap elemen sebelum
membacanya.

::: try-this
Jalankan `exercises/29/01-malloc.c` dan jawab `0`, lalu `-3`, lalu
`abc` untuk pertanyaan pertama. Lalu ketik `3` dan akhiri input dengan
Ctrl+D sesudah pembacaan pertama. `return` mana yang diambil setiap
kali jalan?
:::

## `calloc`: memori berisi nol

`calloc(count, size)` meminta `count` elemen masing-masing `size` byte,
dan mengisi setiap byte dengan nol. Untuk penghitung dan total, yang
harus mulai dari 0, ini menghemat satu loop. Ini
`exercises/29/02-calloc.c`:

```c
// Chapter 29 example: calloc gives memory that is already set to zero,
// here one counter per letter of the alphabet.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o calloc exercises/29/02-calloc.c
// Run:     ./calloc

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const char *text = "She sells sea shells by the sea shore";
    size_t *counts = calloc(26, sizeof *counts);
    if (counts == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    for (const char *p = text; *p != '\0'; p++) {
        bool is_letter = isalpha(*p);
        if (is_letter) {
            counts[tolower(*p) - 'a']++;
        }
    }

    for (size_t i = 0; i < 26; i++) {
        if (counts[i] > 0) {
            printf("%c: %zu\n", (char) ('a' + i), counts[i]);
        }
    }

    free(counts);
    return 0;
}
```

Output:

    a: 2
    b: 1
    e: 7
    h: 4
    l: 4
    o: 1
    r: 1
    s: 8
    t: 1
    y: 1

- **`calloc(26, sizeof *counts)`** menerima jumlah dan ukuran elemen
  secara terpisah dan mengalikannya sendiri; kalau hasil kalinya
  terlalu besar untuk `size_t`, ia mengembalikan `NULL` dan bukan blok
  yang terlalu kecil.
- **`tolower(*p) - 'a'`** mengubah huruf menjadi 0 sampai 25: kode `a`
  sampai `z` berurutan (Bab 13).
- **`counts[...]++`** adalah pernyataan tersendiri, jadi `++` boleh
  menurut aturan buku ini.

Di sini ukurannya selalu 26, jadi `size_t counts[26] = {0};` di stack
akan sama saja. `calloc` untuk kasus ketika angkanya datang dari input.

## Membesarkan blok dengan `realloc`

Sering kali program tidak tahu jumlahnya bahkan saat mulai membaca: ia
membaca angka sampai input berakhir. Jawabannya adalah mulai dengan
blok kecil dan membesarkannya ketika penuh. `realloc(pointer,
new_size)` melakukan itu: ia mengembalikan alamat blok sebesar
`new_size` byte yang diawali isi lama. Ia bisa membesarkan blok di
tempatnya, atau mengambil blok baru, menyalin isinya dan membebaskan
yang lama, jadi alamatnya bisa berubah. Ini `exercises/29/03-grow.c`:

```c
// Chapter 29 example: a list that grows as numbers come in. When it is
// full, realloc doubles its capacity. The result goes into a temporary
// pointer first, so the old block is not lost if realloc fails.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grow exercises/29/03-grow.c
// Run:     ./grow
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t capacity = 4;
    size_t count = 0;
    int *numbers = malloc(capacity * sizeof *numbers);
    if (numbers == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    char line[50] = "";
    int value = 0;
    printf("Type numbers, one per line. End with Ctrl+D.\n");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory; keeping what was read.");
                break;
            }
            numbers = bigger;
            capacity = new_capacity;
            printf("(capacity now %zu)\n", capacity);
        }
        numbers[count] = value;
        count++;
    }

    printf("%zu numbers:", count);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", numbers[i]);
    }
    printf("\n");

    free(numbers);
    return 0;
}
```

Satu kali jalan:

    Type numbers, one per line. End with Ctrl+D.
    5
    8
    13
    abc
    Skipped.
    2
    7
    (capacity now 8)
    1
    9
    4
    8 numbers: 5 8 13 2 7 1 9 4

Daftarnya adalah tiga variabel: `numbers` (bloknya), `count` (berapa
yang terpakai) dan `capacity` (berapa yang muat). Ini kapasitas dan
jumlah dari Bab 23, dengan satu perbedaan: ketika `count` mencapai
`capacity`, daftarnya membesar alih-alih menolak.

**Hasil `realloc` masuk ke pointer sementara.** Kalau `realloc` tidak
bisa mendapat memorinya, ia mengembalikan `NULL` dan membiarkan blok
lama seperti semula. Kalau ditulis

```c
numbers = realloc(numbers, new_capacity * sizeof *numbers);   // wrong
```

kegagalan akan menimpa `numbers` dengan `NULL`. Blok lamanya masih ada,
tapi tidak ada lagi yang menyimpan alamatnya: angka-angka yang sudah
dibaca hilang, dan bloknya tidak pernah bisa dibebaskan. Dengan
`bigger`, program bisa menyimpan apa yang sudah dimilikinya. Sesudah
`realloc` berhasil, hanya alamat baru yang boleh dipakai; alamat lama
mungkin menunjuk ke blok yang sudah dibebaskan.

**Kapasitasnya berlipat dua**: 4, 8, 16, 32. Menambah satu elemen
setiap kali akan memanggil `realloc` untuk setiap angka, dan setiap
panggilan mungkin menyalin seluruh daftar. Dengan berlipat dua, elemen
yang disalin sepanjang program berjumlah kurang dari kapasitas
terakhir, dan sesudah pembesaran pertama paling sedikit separuh blok
terpakai.

::: try-this
Ubah kapasitas awal di `exercises/29/03-grow.c` menjadi 1 dan ketik 10
angka. Berapa kali baris kapasitas muncul? Lalu ubah `capacity * 2`
menjadi `capacity + 1` dan hitung lagi.
:::

## Daftar sebagai fungsi

Supaya daftar bisa dipakai di lebih dari satu tempat, kodenya masuk ke
fungsi. Struct, yang menyatukan ketiga variabel menjadi satu, datang di
Bab 31. Sampai saat itu ketiganya tetap terpisah, dan fungsi yang
mengubahnya butuh alamatnya, seperti pointer ke jumlah di Bab 26. Ini
`exercises/29/04-list-functions.c`:

```c
// Chapter 29 example: the growable list as functions. The list is three
// variables in main; the functions receive their addresses so they can
// change them, including the pointer to the data itself (int **).
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o list-functions exercises/29/04-list-functions.c
// Run:     ./list-functions

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(int **data, size_t *count, size_t *capacity, int value) {
    if (*count == *capacity) {
        size_t new_capacity = 4;
        if (*capacity > 0) {
            new_capacity = *capacity * 2;
        }
        int *bigger = realloc(*data, new_capacity * sizeof **data);
        if (bigger == NULL) {
            return false;
        }
        *data = bigger;
        *capacity = new_capacity;
    }
    (*data)[*count] = value;
    (*count)++;
    return true;
}

void list_print(const int *data, size_t count, size_t capacity) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", count, capacity);
}

int main(void) {
    int *squares = NULL;                // empty list: no block yet
    size_t count = 0;
    size_t capacity = 0;

    list_print(squares, count, capacity);
    for (int n = 1; n <= 9; n++) {
        if (!list_append(&squares, &count, &capacity, n * n)) {
            puts("Not enough memory.");
            break;
        }
        if (n == 1 || n == 5 || n == 9) {
            list_print(squares, count, capacity);
        }
    }

    free(squares);
    return 0;
}
```

Output:

    [] (0 used, capacity 0)
    [1] (1 used, capacity 4)
    [1, 4, 9, 16, 25] (5 used, capacity 8)
    [1, 4, 9, 16, 25, 36, 49, 64, 81] (9 used, capacity 16)

- **`int **data`** adalah pointer ke pointer. `list_append` bisa
  memindahkan bloknya, dan saat itu `squares` milik pemanggil harus
  berubah. Untuk mengubah variabel `int` milik pemanggil, `count`,
  fungsinya butuh `int *`; untuk mengubah variabel `int *` milik
  pemanggil, `squares`, ia butuh `int **`. Panggilannya mengirim
  `&squares`, alamat variabel pointer-nya.
- **Di dalamnya**, `*data` adalah pointer milik pemanggil, jadi
  `*data = bigger;` menyimpan alamat baru di `squares`.
  `(*data)[*count]` adalah elemen di ujung. Tanda kurungnya perlu: `[]`
  mengikat lebih kuat daripada `*`, jadi `*data[*count]` berarti
  `*(data[*count])`. Begitu juga `(*count)++;`; `*count++` akan
  menggeser pointer `count` dan bukan menambah 1 ke jumlahnya.
- **Daftar kosong adalah `NULL` dengan jumlah dan kapasitas 0.**
  `realloc(NULL, size)` bekerja seperti `malloc(size)`, jadi tambahan
  pertama tidak butuh kasus khusus. Kapasitas pertama 4; sesudah itu
  berlipat dua.
- **`list_print` hanya membaca**, jadi ia menerima bloknya sebagai
  `const int *data` dan jumlah serta kapasitasnya sebagai nilai. Dengan
  daftar kosong ia menerima `NULL`, dan itu tidak masalah karena
  loop-nya tidak pernah membaca lewat pointer itu.
- **`main` membebaskan bloknya sekali, di akhir.** `free(NULL)` tidak
  melakukan apa-apa, jadi ini benar bahkan kalau tidak pernah ada yang
  ditambahkan.

## Mengembalikan memori dari fungsi

Bab 26 menunjukkan apa yang salah ketika fungsi mengembalikan alamat
variabel lokal. Fungsi yang sama dengan array lokal:

```c
int *make_range(int first) {
    int values[5];
    for (int i = 0; i < 5; i++) {
        values[i] = first + i;
    }
    return values;
}
```

    local.c: In function 'make_range':
    local.c:8:12: warning: function returns address of local variable [-Wreturn-local-addr]
        8 |     return values;
          |            ^~~~~~

`values` ada di stack dan berakhir bersama panggilannya. Blok dari heap
tidak: ia tetap ada sampai `free`, jadi alamatnya masih berlaku sesudah
return. Ini `exercises/29/05-return-heap.c`:

```c
// Chapter 29 example: functions that return memory from the heap. The
// block stays alive after the function returns; the caller owns it and
// must free it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-heap exercises/29/05-return-heap.c
// Run:     ./return-heap

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new array of count numbers starting at first, or NULL.
// The caller must free it.
int *make_range(int first, size_t count) {
    int *values = malloc(count * sizeof *values);
    if (values == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < count; i++) {
        values[i] = first + (int) i;
    }
    return values;
}

// Returns a new string with text written times times, or NULL.
// The caller must free it.
char *repeat(const char *text, size_t times) {
    size_t length = strlen(text);
    char *result = malloc(length * times + 1);     // + 1 for the '\0'
    if (result == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < times; i++) {
        memcpy(result + i * length, text, length);
    }
    result[length * times] = '\0';
    return result;
}

int main(void) {
    int *range = make_range(10, 5);
    char *line = repeat("=-", 12);
    if (range == NULL || line == NULL) {
        puts("Not enough memory.");
        free(range);
        free(line);
        return 1;
    }

    puts(line);
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", range[i]);
    }
    printf("\n");
    puts(line);

    free(range);
    free(line);
    return 0;
}
```

Output:

    =-=-=-=-=-=-=-=-=-=-=-=-
    10 11 12 13 14 
    =-=-=-=-=-=-=-=-=-=-=-=-

- **`make_range`** mengambil blok, mengisinya, dan mengembalikan
  alamatnya. Variabel lokal `values` (pointer-nya) berakhir bersama
  panggilannya, tapi blok yang ditunjuknya tidak.
- **`repeat`** menyusun string: `length * times` karakter ditambah satu
  byte untuk `'\0'`. `memcpy(destination, source, n)` dari `<string.h>`
  menyalin tepat `n` byte; di sini ia menyalin teks tanpa `'\0'`-nya,
  yang ditulis sekali di akhir.
- **Keduanya mengembalikan `NULL` kalau `malloc` gagal**, dan pemanggil
  memeriksanya. Kalau satu panggilan berhasil dan yang lain gagal,
  jalur error-nya membebaskan keduanya: `free` pada yang `NULL` tidak
  melakukan apa-apa.
- **Komentar di atas setiap fungsi menyatakan bahwa pemanggil harus
  membebaskan hasilnya.** Tidak ada apa pun di tipe `int *` yang
  menyatakannya; pointer ke blok dari `malloc`, ke array lokal, dan ke
  literal semuanya terlihat sama.

Ini jalan keluar keempat dari masalah di Bab 26: kembalikan memori yang
hidup lebih lama dari fungsinya, dan jadikan pemanggil yang bertanggung
jawab atasnya.

## Menyalin string

Pekerjaan yang umum adalah menyimpan salinan string yang aslinya akan
berubah, seperti buffer baris yang dipakai ulang oleh `fgets`. Banyak
library C punya `strdup` untuk itu. Fungsi itu bukan bagian dari C17
(ia ada di C23 dan di POSIX), jadi dengan opsi buku ini GCC tidak
mengenalnya:

    copy.c: In function 'main':
    copy.c:6:18: error: implicit declaration of function 'strdup'; did you mean 'strcmp'? [-Wimplicit-function-declaration]
        6 |     char *copy = strdup("Keiko");
          |                  ^~~~~~
          |                  strcmp
    copy.c:6:18: error: initialization of 'char *' from 'int' makes pointer from integer without a cast [-Wint-conversion]

Fungsinya hanya dua baris dengan `malloc` dan `memcpy`, jadi buku ini
menulisnya sendiri. Ini `exercises/29/06-copy-string.c`:

```c
// Chapter 29 example: copy_string, a heap copy of a string. Each name
// read into the one line buffer is copied, so the list keeps its own
// text when the buffer is reused.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy-string exercises/29/06-copy-string.c
// Run:     ./copy-string

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;     // the characters and the '\0'
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

int main(void) {
    char line[50] = "";
    char *names[3] = {NULL};
    size_t count = 0;

    while (count < 3) {
        printf("Name %zu: ", count + 1);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        names[count] = copy_string(line);
        if (names[count] == NULL) {
            puts("Not enough memory.");
            break;
        }
        count++;
    }

    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s\n", i + 1, names[i]);
    }

    for (size_t i = 0; i < count; i++) {
        free(names[i]);                 // main owns every copy
    }
    return 0;
}
```

Satu kali jalan:

    Name 1: Keiko
    Name 2: Budi
    Name 3: Ana
    1. Keiko
    2. Budi
    3. Ana

- **`strlen(text) + 1`**: salinannya butuh tempat untuk `'\0'`, dan
  `memcpy` menyalinnya bersama karakter lain.
- **`names[count] = copy_string(line);`** menyimpan alamat blok baru,
  jadi setiap nama punya memorinya sendiri. Ini array berisi pointer
  dari Bab 28, sekarang dengan teks yang dibaca saat program jalan, dan
  dengan nama sepanjang apa pun sampai ukuran barisnya.
- **Setiap salinan dibebaskan** dalam loop di akhir, satu `free` untuk
  setiap `copy_string`.

::: try-this
Di `exercises/29/06-copy-string.c`, ganti `copy_string(line)` dengan
`line`, dan hapus loop `free`-nya. Ketik tiga nama. Apa isi daftarnya,
dan kenapa?
:::

## Kepemilikan: siapa yang membebaskan

Setiap blok harus dibebaskan tepat sekali, jadi untuk setiap pointer ke
blok heap program harus tahu bagian kode mana yang bertanggung jawab
atasnya. Bagian itu adalah **pemilik** bloknya. Aturan yang diikuti buku
ini:

- **Fungsi yang mengembalikan blok baru menyerahkannya ke pemanggil.**
  Pemanggil memilikinya dan harus membebaskannya, dan komentar fungsinya
  menyatakan hal itu: `make_range`, `repeat`, `copy_string`.
- **Fungsi yang menerima pointer hanya memakainya**, kecuali nama dan
  komentarnya menyatakan lain. `list_print` dan `strlen` tidak pernah
  membebaskan argumennya.
- **Siapa yang menyimpan pointer di sebuah daftar memiliki apa yang
  ditunjuknya** sampai dibebaskan atau diserahkan. `main` di
  `06-copy-string.c` memiliki setiap salinan di `names`.
- **Fungsi yang menerima dan mengubah pointer milik pemilik**, seperti
  `list_append` lewat `int **`, membiarkan kepemilikannya tetap di
  pemanggil; ia hanya mengganti satu blok dengan blok lain.

Kalau tidak jelas siapa pemilik sebuah blok, dua bagian kode akan
membebaskannya, atau tidak ada yang membebaskannya.

## Membaca baris sepanjang apa pun

`fgets` dengan array 50 byte memotong baris yang lebih panjang, dan
Bab 18 membuang sisanya. Dengan `realloc`, buffer-nya bisa membesar
sampai seluruh baris muat. Ini `exercises/29/07-read-line.c`, yang
membaca satu karakter setiap kali dengan `getchar`:

```c
// Chapter 29 example: read a line of any length. The buffer starts
// small and doubles with realloc whenever it is full.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-line exercises/29/07-read-line.c
// Run:     ./read-line
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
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
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    int number = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        number++;
        printf("%d: %zu characters, starts \"%.10s\"\n", number, strlen(line), line);
        free(line);
    }
    printf("%d lines\n", number);
    return 0;
}
```

Satu kali jalan dengan input dari `printf`, di mana `%0300d` mencetak
angka 0 yang diisi nol sampai 300 karakter, dan baris terakhir tidak
punya `\n`:

```bash
(echo short; printf '%0300d\n' 0; echo; printf 'no newline at end') | ./read-line
```

Output:

    1: 5 characters, starts "short"
    2: 300 characters, starts "0000000000"
    3: 0 characters, starts ""
    4: 17 characters, starts "no newline"
    4 lines

- **Buffer-nya mulai dari 16 byte** dan berlipat dua ketika hanya
  tersisa satu tempat, yang disimpan untuk `'\0'`. Baris 300 karakter
  membuatnya tumbuh menjadi 32, 64, 128, 256 dan 512.
- **Akhir input** menjadi `NULL` hanya kalau tidak ada karakter yang
  terbaca sama sekali. Baris kosong mengembalikan string kosong, dan
  baris terakhir tanpa `\n` tetap dikembalikan.
- **`read_line` mengembalikan blok baru di setiap panggilan**, dan
  pemanggil membebaskan masing-masing ketika selesai memakainya. Loop di
  `main` membebaskan `line` sebelum membaca baris berikutnya.
- **`c` bertipe `int`**, karena `getchar` mengembalikan `EOF`, yang
  bukan nilai `char` (Bab 18). Ia disimpan sebagai `(char) c` hanya
  sesudah pemeriksaan.

Hal yang sama bisa dilakukan dengan `fgets` sepotong-sepotong: baca ke
array tetap, tambahkan ke buffer yang membesar, dan ulangi sampai
potongannya diakhiri `'\n'`. Satu karakter setiap kali lebih pendek
ditulis, dan untuk input yang diketik atau dialirkan ke program sudah
cukup cepat.

## Kesalahan dengan memori heap

Compiler hampir tidak memeriksa satu pun dari ini. Kesalahan-kesalahan
ini punya nama, karena setiap programmer C menemuinya:

- **Leak** (kebocoran): blok yang tidak pernah dibebaskan, biasanya
  karena pointer terakhir ke blok itu ditimpa atau keluar dari scope.
  `malloc` di dalam loop tanpa `free` pasangannya bocor sekali setiap
  putaran.
- **Use after free**: membaca atau menulis blok sesudah `free`.
  Pointer-nya masih menyimpan alamat lama, tapi memorinya mungkin sudah
  diberikan ke `malloc` lain. Satu kebiasaan membantu: isi pointer
  dengan `NULL` tepat sesudah membebaskannya, kalau pointer itu masih
  dipakai, supaya pemakaian berikutnya langsung crash dan bukan membaca
  data basi.
- **Double free**: membebaskan blok yang sama dua kali. glibc sering
  menyadarinya dan menghentikan program dengan
  `free(): double free detected in tcache 2` dan
  `Aborted (core dumped)`, tapi tidak selalu.
- **Buffer overrun**: menulis melewati ujung blok, paling sering karena
  lupa `+ 1` untuk `'\0'` atau `* sizeof *p`. Byte sesudah blok mungkin
  milik catatan internal heap, dan program gagal belakangan, di sebuah
  `malloc` atau `free` yang jauh dari kesalahannya.
- **Membebaskan yang bukan dari `malloc`**: array lokal, literal, atau
  pointer ke tengah sebuah blok.

Setiap kesalahan ini bisa membuat program mencetak output yang benar
saat dicoba dan gagal belakangan. GCC memberi warning untuk beberapa
kasus sederhana saat compile, seperti pointer yang dipakai tepat
sesudah `free` di fungsi yang sama. Bab 30 menunjukkan alat yang
menemukan sisanya saat program berjalan: AddressSanitizer.

## PR

File PR ada di `exercises/29/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, kecuali Soal 4, yang berjenis "perbaiki
error".

::: homework
### Soal 1 — Salinan terbalik

Buka `exercises/29/homework/01-reversed-copy.c`. Tulis
`int *reversed_copy(const int *values, size_t count)`, yang
mengembalikan array heap baru berisi angka-angkanya dengan urutan
terbalik, atau `NULL`. `main` mencetaknya dan membebaskannya:

    Original: 3 1 4 1 5 9 2 6
    Reversed: 6 2 9 5 1 4 1 3

### Soal 2 — Menggabungkan dengan ukuran tepat

Buka `exercises/29/homework/02-join.c`. Tulis
`char *join(const char *words[], size_t count, const char *separator)`,
yang menjumlahkan panjangnya dulu, mengambil satu blok dengan ukuran
yang tepat, dan mengisinya. Gabungkan ketiga gerakan, lalu satu, lalu
tidak ada:

    [rock, paper, scissors] (21 characters)
    [rock] (4 characters)
    [] (0 characters)

### Soal 3 — Angka di atas rata-rata

Buka `exercises/29/homework/03-number-list.c`. Baca bilangan bulat
sampai akhir input ke daftar yang mulai dengan kapasitas 2 dan berlipat
dua. Lewati baris yang bukan angka. Cetak jumlahnya, kapasitasnya,
rata-ratanya, dan angka-angka di atasnya. Untuk input `12`, `7`, `x`,
`30`, `18`, `3`:

    Skipped.
    5 numbers, capacity 8
    Average: 14.0
    Above average: 30 18

### Soal 4 — Perbaiki kesalahan memori

Buka `exercises/29/homework/04-fix-memory.c`. Ada empat kesalahan:
`malloc` yang tidak diperiksa, leak, use after free, dan `realloc` yang
kehilangan blok lama kalau gagal. GCC memberi warning untuk salah
satunya. Perbaiki keempatnya supaya programnya mencetak:

    Hello, Keiko!
    Hello, Budi!
    Scores: 70 85 90 95

### Tantangan — Baris terbalik

Buka `exercises/29/homework/05-reverse-lines.c`. Baca setiap baris,
sepanjang apa pun, dengan `read_line`, ke array `char *` yang bisa
membesar. Di akhir input, cetak baris-barisnya dengan urutan terbalik
beserta nomor aslinya, lalu bebaskan semuanya:

    3: three
    2: two
    1: one
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](29-dynamic-memory-solutions.html).
