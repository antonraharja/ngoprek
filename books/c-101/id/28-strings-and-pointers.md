# 28. String dan pointer

String di C adalah array `char` yang diakhiri `'\0'` (Bab 13). Bab 27
menunjukkan bahwa array yang dikirim ke fungsi berubah menjadi pointer
ke elemen pertamanya. Gabungkan keduanya, dan sebagian besar pengolahan
string di C menjadi urusan pointer: `const char *` di prototipe
`printf` (Bab 25), fungsi pencarian `strchr` dan `strstr` yang
dijanjikan di Bab 14, dan daftar nama tanpa menyalin teks.

Bab ini membahas:

1. Perbedaan `char text[]` dan `char *text`.
2. Kenapa string literal tidak boleh diubah, dan bagaimana
   `const char *` melindunginya.
3. Menelusuri string dengan pointer.
4. `strchr`, `strrchr` dan `strstr`, dan posisi dari pengurangan
   pointer.
5. Memecah teks menjadi field, dan kenapa buku ini tidak memakai
   `strtok`.
6. Daftar string sebagai array berisi pointer, dan mengurutkannya
   dengan `qsort`.
7. Menyusun string sepotong demi sepotong dengan `snprintf` di sebuah
   offset.

Contoh-contohnya ada di `exercises/28/`.

## `char[]` atau `char *`

Dua baris ini mirip, tapi membuat dua hal yang berbeda:

```c
char word[] = "lamp";
const char *label = "lamp";
```

- **`word`** adalah array berisi 5 `char`, `'l' 'a' 'm' 'p' '\0'`.
  Literal-nya hanya nilai awal: karakternya **disalin** ke array, dan
  array itu milik fungsinya, seperti variabel lokal lain.
- **`label`** adalah satu pointer. Literal `"lamp"` disimpan sekali, di
  bagian memori program yang hidup selama program berjalan, dan `label`
  menyimpan alamat karakter pertamanya. Tidak ada yang disalin.

Ini `exercises/28/01-array-or-pointer.c`:

```c
// Chapter 28 example: a char array holds its own copy of the text; a
// char pointer only holds the address of text stored somewhere else.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-or-pointer exercises/28/01-array-or-pointer.c
// Run:     ./array-or-pointer

#include <stdio.h>

int main(void) {
    char word[] = "lamp";               // an array of 5 chars, a copy
    const char *label = "lamp";         // a pointer to the literal

    printf("sizeof(word):  %zu\n", sizeof(word));
    printf("sizeof(label): %zu\n", sizeof(label));

    word[0] = 'd';                      // the copy can be changed
    printf("word:  %s\n", word);

    label = "lantern";                  // the pointer can point elsewhere
    printf("label: %s\n", label);
    printf("label[1]: %c\n", label[1]);
    return 0;
}
```

Output:

    sizeof(word):  5
    sizeof(label): 8
    word:  damp
    label: lantern
    label[1]: a

- **`sizeof(word)`** adalah ukuran array: 4 huruf dan `'\0'`.
- **`sizeof(label)`** adalah ukuran sebuah pointer, 8 byte di Ubuntu
  64-bit, apa pun teks yang ditunjuknya. Ini jebakan `sizeof` dari
  Bab 27 lagi: hanya array yang tahu ukurannya sendiri.
- **`word[0] = 'd'`** mengubah array, yang merupakan salinan milik
  program sendiri.
- **`label = "lantern"`** membuat pointer-nya menunjuk ke literal lain.
  Array tidak bisa begitu: `word = "lantern";` adalah error, seperti
  yang ditunjukkan Bab 13.
- **`label[1]`** berjalan karena `a[i]` adalah `*(a + i)` untuk pointer
  apa pun (Bab 27), bukan hanya untuk array.

Pakai array kalau program perlu mengubah teksnya atau mengisinya,
misalnya dengan `fgets`. Pakai `const char *` kalau teksnya tetap,
seperti pesan atau nama di sebuah tabel.

## String literal hanya bisa dibaca

Compiler menyimpan literal di memori yang hanya boleh dibaca oleh
program. Menulis ke literal tidak diperbolehkan, tapi C tidak
menghentikanmu saat compile kecuali kamu menulis `const`. Ini
`exercises/28/02-change-literal.c`:

```c
// Chapter 28 example: changing a string literal through a char pointer.
// It compiles without a warning, and the program crashes when it runs.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o change-literal exercises/28/02-change-literal.c
// Run:     ./change-literal

#include <stdio.h>

int main(void) {
    char *name = "keiko";               // should be const char *

    printf("Before: %s\n", name);
    name[0] = 'K';                      // writes into read-only memory
    printf("After:  %s\n", name);
    return 0;
}
```

Program ini bisa di-compile tanpa warning, dan jalannya berakhir
seperti ini:

```bash
./change-literal
```

Output:

    Before: keiko
    Segmentation fault (core dumped)

**Segmentation fault** adalah sistem operasi yang menghentikan program
karena menyentuh memori dengan cara yang tidak boleh, di sini menulis ke
halaman memori yang hanya bisa dibaca. `printf` kedua tidak pernah
tercapai.

Tipe string literal adalah `char[]` karena alasan sejarah, lebih tua
dari `const`, jadi `char *name = "keiko";` diterima. Tulis
`const char *`, dan compiler menangkap kesalahannya:

```c
const char *name = "keiko";
```

    exercises/28/02-change-literal.c: In function 'main':
    exercises/28/02-change-literal.c:12:13: error: assignment of read-only location '*name'
       12 |     name[0] = 'K';                      // writes into read-only memory
          |             ^

Ini error yang ditunjukkan Bab 26 untuk `const int *`. **Pointer ke
string literal di buku ini selalu `const char *`.** Untuk mendapatkan
teks yang bisa diubah, salin ke array: `char name[] = "keiko";`.

::: note
GCC punya opsi yang membuat tipe literal menjadi `const char[]`,
sehingga `char *name = "keiko";` memberi warning: `-Wwrite-strings`.
Opsi itu tidak termasuk dalam `-Wall` atau `-Wextra`. Menulis `const`
sendiri sudah cukup.
:::

## Parameter `const char *`

Sejak Bab 22, fungsi yang membaca string ditulis dengan parameter
seperti `const char text[]`. Bab 27 menunjukkan bahwa parameter array
sebenarnya pointer, jadi dua baris ini artinya persis sama:

```c
size_t count_char(const char text[], char wanted);
size_t count_char(const char *text, char wanted);
```

Mulai sekarang buku ini menulis **`const char *`**, bentuk yang dipakai
di library C dan dokumentasinya. Bab 25 menemukannya di prototipe
`printf`. Aturan sebelumnya tetap berlaku:

- **`const char *text`**: fungsinya membaca string. Pemanggil bisa
  mengirim array, literal, atau `const char *` lain.
- **`char *out, size_t size`**: fungsinya menulis ke array milik
  pemanggil dan butuh ukurannya, yang tidak bisa diketahui dari
  pointer-nya.

String tidak butuh parameter jumlah, karena `'\0'` menandai ujungnya.

## Menelusuri string dengan pointer

Loop di Bab 22 memakai indeks, `text[i]`, sampai `text[i]` bernilai
`'\0'`. Dengan pointer, loop-nya menggeser pointer itu sendiri, satu
`char` setiap kali, dan membaca `*p`. Ini `exercises/28/03-walk.c`:

```c
// Chapter 28 example: walking through a string with a pointer instead
// of an index. The loop stops at the '\0' at the end.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o walk exercises/28/03-walk.c
// Run:     ./walk

#include <ctype.h>
#include <stdio.h>

size_t count_char(const char *text, char wanted) {
    size_t count = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (*p == wanted) {
            count++;
        }
    }
    return count;
}

void make_upper(char *text) {
    for (char *p = text; *p != '\0'; p++) {
        *p = toupper(*p);
    }
}

void print_spaced(const char *text) {
    while (*text != '\0') {
        printf("%c ", *text);
        text++;                         // moves the local copy only
    }
    printf("\n");
}

int main(void) {
    char name[20] = "banana bread";

    printf("'a' appears %zu times\n", count_char(name, 'a'));
    print_spaced(name);
    make_upper(name);
    printf("%s\n", name);
    return 0;
}
```

Output:

    'a' appears 4 times
    b a n a n a   b r e a d 
    BANANA BREAD

- **`for (const char *p = text; *p != '\0'; p++)`**: `p` mulai di
  karakter pertama dan pindah ke karakter berikutnya setiap putaran.
  `*p` adalah karakter yang ditunjuknya. Loop-nya tidak butuh indeks
  maupun panjang.
- **`make_upper`** menulis lewat pointer, `*p = toupper(*p);`, jadi
  parameternya `char *` tanpa `const`.
- **`print_spaced`** menggeser parameternya sendiri, `text++`. Parameter
  adalah salinan (Bab 21), jadi ini hanya menggeser pointer milik
  fungsi itu; `name` di `main` tetap menunjuk ke awal.

Loop dengan indeks dan dengan pointer menghasilkan kode yang hampir
sama. Pakai yang lebih jelas dibaca; loop pointer umum di kode C yang
akan kamu baca, dan menjadi pilihan wajar ketika sebuah fungsi
mengembalikan posisi di dalam string, seperti fungsi-fungsi pencarian.

::: try-this
Tulis `size_t count_vowels(const char *text)` di
`exercises/28/03-walk.c` dengan loop pointer, dan panggil dari `main`.
Lalu coba ubah `*p` di dalam `count_char`. Apa kata GCC?
:::

## Mencari: `strchr`, `strrchr`, `strstr`

Bab 14 menunda fungsi-fungsi ini, karena hasilnya pointer. Ketiganya
ada di `<string.h>`:

| Fungsi | Mencari | Mengembalikan |
|---|---|---|
| `strchr(text, c)` | `c` pertama di `text` | pointer ke sana, atau `NULL` |
| `strrchr(text, c)` | `c` terakhir di `text` | pointer ke sana, atau `NULL` |
| `strstr(text, part)` | tempat pertama `part` dimulai | pointer ke sana, atau `NULL` |

Pointer ke hasil temuan lebih berguna daripada ya atau tidak: dari situ
program bisa mencetak teks sesudahnya, melanjutkan pencarian
sesudahnya, atau menghitung posisinya. Ini `exercises/28/04-search.c`:

```c
// Chapter 28 example: strchr, strrchr and strstr return a pointer to
// the match, or NULL. Pointer subtraction turns a match into a position.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/28/04-search.c
// Run:     ./search

#include <stddef.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *email = "budi.santoso@mail.example.com";

    const char *at = strchr(email, '@');
    if (at != NULL) {
        ptrdiff_t position = at - email;
        printf("'@' at position %td\n", position);
        printf("Domain: %s\n", at + 1);
        printf("User:   %.*s\n", (int) position, email);
    }

    const char *last_dot = strrchr(email, '.');
    if (last_dot != NULL) {
        printf("Last '.' at position %td, ending: %s\n", last_dot - email, last_dot);
    }

    const char *found = strstr(email, "example");
    if (found != NULL) {
        printf("\"example\" starts at position %td\n", found - email);
    }

    if (strchr(email, '#') == NULL) {
        printf("No '#' in the address\n");
    }
    return 0;
}
```

Output:

    '@' at position 12
    Domain: mail.example.com
    User:   budi.santoso
    Last '.' at position 25, ending: .com
    "example" starts at position 18
    No '#' in the address

- **Periksa `NULL` dulu.** Kalau tidak ada yang cocok, hasilnya `NULL`,
  dan `at + 1` atau `printf("%s", at)` akan memakai pointer ke tidak
  ada apa-apa (Bab 26).
- **`at + 1`** menunjuk satu karakter sesudah `@`, jadi `%s` mencetak
  sisa string dari situ: domain-nya. Tidak ada salinan; teksnya sama,
  dibaca dari titik awal yang lebih belakang.
- **`at - email`** mengurangkan dua pointer ke string yang sama, yang
  menghasilkan jumlah elemen di antara keduanya: posisi `@`, sebagai
  indeks. Tipe selisih pointer adalah **`ptrdiff_t`**, dari
  `<stddef.h>`, tipe integer bertanda; `printf` mencetaknya dengan
  **`%td`**. Mengurangkan pointer ke dua array yang berbeda tidak
  diperbolehkan dan memberi angka tanpa arti.
- **`%.*s`** mencetak paling banyak sejumlah karakter dari sebuah
  string. Tanda `.` dari `%.2f` (Bab 9) juga berlaku untuk `%s`, di mana
  ia membatasi jumlah karakter, dan `*` berarti "ambil angkanya dari
  argumen berikutnya", yang harus berupa `int`. Jadi
  `printf("%.*s", 12, email)` mencetak 12 karakter pertama: bagian
  sebelum `@`, tanpa menyalinnya ke mana pun.

Hasil `strchr` pada `const char *` kembali sebagai `char *`, karena
alasan sejarah yang sama dengan tipe literal. Simpan di `const char *`,
seperti di atas, supaya `const`-nya tidak hilang.

::: try-this
Di `exercises/28/04-search.c`, cetak bagian domain sebelum `.`
pertamanya dengan `strchr(at, '.')` dan `%.*s`. Lalu ubah `email`
menjadi teks tanpa `@` dan jalankan lagi.
:::

## Memecah teks menjadi field

Baris seperti `Budi,12,,Bandung` berisi field yang dipisahkan koma.
Untuk memecahnya, cari setiap koma dengan `strchr`, dan pakai bagian
dari awal saat ini sampai koma itu. Field berikutnya mulai tepat
sesudah koma. Ini `exercises/28/05-split.c`:

```c
// Chapter 28 example: split a line at every comma with strchr, without
// changing the line. Each field is a start pointer and a length.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o split exercises/28/05-split.c
// Run:     ./split

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_fields(const char *line) {
    const char *start = line;
    int number = 1;

    while (true) {
        const char *comma = strchr(start, ',');
        size_t length = 0;
        if (comma != NULL) {
            length = comma - start;
        } else {
            length = strlen(start);     // the last field
        }

        printf("%d: [%.*s]\n", number, (int) length, start);
        number++;

        if (comma == NULL) {
            break;
        }
        start = comma + 1;              // the next field starts after it
    }
}

int main(void) {
    const char *line = "Budi,12,,Bandung";

    print_fields(line);
    printf("Line afterwards: %s\n", line);
    return 0;
}
```

Output:

    1: [Budi]
    2: [12]
    3: []
    4: [Bandung]
    Line afterwards: Budi,12,,Bandung

Sebuah field digambarkan oleh dua nilai: pointer ke awalnya, dan
panjangnya. `comma - start` adalah panjangnya, karena `comma` selalu
berada di `start` atau sesudahnya. Field terakhir tidak punya koma
sesudahnya, jadi panjangnya adalah sisa string. Tidak ada yang disalin
dan barisnya tidak diubah, karena itu ia bisa berupa `const char *` ke
sebuah literal.

Field kosong di antara dua koma keluar sebagai `[]`, jadi program tahu
field ketiga tidak diisi. Pada data seperti tabel (Bab 36 membaca file
jenis ini), itu penting: field keempat tetap field keempat.

Untuk menyimpan field sebagai string tersendiri, salin ke array:
`snprintf(field, sizeof(field), "%.*s", (int) length, start);` menulis
paling banyak `length` karakter dan menambahkan `'\0'`.

## `strtok`, untuk dikenali

`<string.h>` punya fungsi yang dibuat untuk memecah: `strtok`. Kamu akan
menemuinya di kode orang lain, jadi berikut cara kerjanya dan kenapa
buku ini tidak memakainya. Ini `exercises/28/06-strtok.c`:

```c
// Chapter 28 example: strtok, for recognition. It writes '\0' into the
// line, skips empty fields, and keeps its position in a hidden variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o strtok exercises/28/06-strtok.c
// Run:     ./strtok

#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "Budi,12,,Bandung";     // an array: strtok changes it

    char *field = strtok(line, ",");        // first call: the line
    while (field != NULL) {
        printf("[%s]\n", field);
        field = strtok(NULL, ",");          // later calls: NULL
    }

    printf("Line afterwards: %s\n", line);
    return 0;
}
```

Output:

    [Budi]
    [12]
    [Bandung]
    Line afterwards: Budi

Tiga masalah terlihat dari jalannya yang singkat ini:

- **Ia mengubah input-nya.** `strtok` menulis `'\0'` di atas setiap
  pemisah yang ditemukannya. Sesudahnya `line` berakhir setelah `Budi`.
  Ia sama sekali tidak bisa dipakai pada literal atau `const char *`:
  itu crash dari awal bab ini.
- **Ia melewati field kosong.** Dua koma berurutan dihitung satu, jadi
  field ketiga yang kosong hilang dan `Bandung` terlihat seperti field
  ke-3.
- **Ia menyimpan state tersembunyi.** Panggilan pertama menerima
  barisnya; panggilan berikutnya mengirim `NULL` dan `strtok`
  melanjutkan dari posisi yang disimpannya di variabel `static`
  tersembunyi (Bab 24). Hanya satu pemecahan yang bisa berjalan dalam
  satu waktu: memecah setiap field lagi dengan `strtok` di dalam
  loop-nya akan menimpa posisi yang disimpan untuk pemecahan luar.

Loop dengan `strchr` tidak punya satu pun masalah ini, jadi buku ini
memecah teks dengan cara itu.

## Daftar string: pointer atau baris

Bab 23 menyimpan daftar string di array `char` dua dimensi seperti
`char names[3][20]`. Untuk daftar teks yang tetap ada cara yang lebih
ringan: **array berisi pointer**, masing-masing menunjuk ke sebuah
literal. Ini `exercises/28/07-name-lists.c`:

```c
// Chapter 28 example: two ways to keep a list of strings. An array of
// const char pointers to literals, and a 2D char array with copies.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o name-lists exercises/28/07-name-lists.c
// Run:     ./name-lists

#include <stdio.h>

void print_list(const char *items[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("  %zu. %s\n", i + 1, items[i]);
    }
}

int main(void) {
    const char *moves[] = {"rock", "paper", "scissors", "lizard", "Spock"};
    size_t move_count = sizeof(moves) / sizeof(moves[0]);
    char names[3][20] = {"Ana", "Budi", "Keiko"};

    printf("sizeof(moves): %zu (%zu pointers)\n", sizeof(moves), move_count);
    printf("sizeof(names): %zu (3 rows of 20)\n", sizeof(names));
    print_list(moves, move_count);

    // Swapping two pointers moves no text.
    const char *temp = moves[0];
    moves[0] = moves[4];
    moves[4] = temp;
    printf("After the swap:\n");
    print_list(moves, move_count);

    // Each row of names is its own copy, so it can be changed.
    names[1][0] = 'R';
    printf("names[1]: %s\n", names[1]);
    return 0;
}
```

Output:

    sizeof(moves): 40 (5 pointers)
    sizeof(names): 60 (3 rows of 20)
      1. rock
      2. paper
      3. scissors
      4. lizard
      5. Spock
    After the swap:
      1. Spock
      2. paper
      3. scissors
      4. lizard
      5. rock
    names[1]: Rudi

| | `const char *moves[5]` | `char names[3][20]` |
|---|---|---|
| Berisi | 5 alamat literal | 3 baris berisi 20 `char` dengan salinan |
| Panjang tiap string | bebas | paling banyak 19 |
| Teks bisa diubah | tidak | ya |
| Menukar dua entri | tukar dua pointer | salin dua string |
| Cocok untuk | daftar tetap: menu, nama gerakan | teks yang dibaca saat program jalan |

- **`const char *moves[]`** tidak menulis ukurannya; initialiser-nya
  punya 5 entri, jadi array-nya punya 5 elemen, masing-masing pointer
  berukuran 8 byte. Setiap string boleh punya panjang sendiri; tidak ada
  baris yang harus muat untuk yang terpanjang.
- **Menukar** dua entri berarti menukar dua alamat dengan pointer
  sementara. Teksnya tetap di tempatnya.
- **`print_list(const char *items[], size_t count)`** adalah parameter
  array biasa: array berisi `const char *`. Bandingkan dengan
  `const char items[][9]` di Bab 23, yang menetapkan panjang setiap
  baris.
- **`names`** menyimpan salinannya sendiri, jadi `names[1][0] = 'R'`
  diperbolehkan. Perubahan yang sama lewat `moves[1]` akan menulis ke
  sebuah literal.

Teks yang dibaca program, dengan `fgets` misalnya, butuh memori
sendiri; array berisi pointer hanya bisa dipakai untuknya kalau setiap
pointer punya sesuatu untuk ditunjuk. Bab 29 memberi setiap string
memorinya sendiri dengan `malloc`.

## Mengurutkan string dengan `qsort`

Bab 27 mengurutkan angka dengan `qsort` dan fungsi pembanding yang
menerima dua pointer `const void *` ke elemen. Untuk string, fungsi
pembanding menyerahkan kedua string ke `strcmp` (Bab 14), yang hasilnya
sudah punya tanda yang dibutuhkan `qsort`. Apa yang ditunjuk pointer
itu bergantung pada cara daftarnya disimpan. Ini
`exercises/28/08-sort-strings.c`:

```c
// Chapter 28 example: sorting strings with qsort. The compare function
// receives pointers to two elements and passes the strings to strcmp.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-strings exercises/28/08-sort-strings.c
// Run:     ./sort-strings

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// For an array of const char *: each element is a pointer, so qsort
// passes a pointer to a pointer.
int compare_pointers(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

// For a 2D char array: each element is a row, so qsort passes the
// address of the row, which is where the string starts.
int compare_rows(const void *a, const void *b) {
    return strcmp(a, b);
}

int main(void) {
    const char *cities[] = {"Medan", "Bandung", "Surabaya", "Ambon", "Denpasar"};
    size_t city_count = sizeof(cities) / sizeof(cities[0]);
    char names[4][20] = {"Keiko", "Ana", "Mei", "Budi"};
    size_t name_count = sizeof(names) / sizeof(names[0]);

    qsort(cities, city_count, sizeof(cities[0]), compare_pointers);
    qsort(names, name_count, sizeof(names[0]), compare_rows);

    for (size_t i = 0; i < city_count; i++) {
        printf("%s ", cities[i]);
    }
    printf("\n");
    for (size_t i = 0; i < name_count; i++) {
        printf("%s ", names[i]);
    }
    printf("\n");
    return 0;
}
```

Output:

    Ambon Bandung Denpasar Medan Surabaya 
    Ana Budi Keiko Mei 

- **Array berisi pointer.** Setiap elemen adalah `const char *`.
  `qsort` mengirim alamat elemen, jadi fungsi pembanding menerima
  pointer ke pointer: `const char *const *` dibaca "pointer ke elemen
  `const`, yang berupa pointer ke `const char`". `*left` lalu adalah
  string-nya. Menyimpan `a` di pointer bertipe sama dengan cast
  `(const int *) a` di Bab 27: `const void *` berubah tanpa cast.
  `qsort` menukar pointer-nya, bukan teksnya.
- **Array `char` 2D.** Setiap elemen adalah satu baris, dan alamat
  sebuah baris adalah alamat `char` pertamanya. Pointer yang dikirim
  `qsort` adalah string-nya sendiri, jadi `strcmp(a, b)` langsung
  berjalan. `qsort` menyalin baris utuh 20 byte untuk menukarnya.

::: warn
Mencampur keduanya bisa di-compile tanpa warning, karena `const void *`
bisa diubah ke tipe pointer apa pun. `strcmp(a, b)` pada array berisi
pointer membandingkan byte alamatnya seolah-olah teks, dan urutannya
keluar salah. Periksa apa sebenarnya satu elemen sebelum menulis fungsi
pembandingnya.
:::

`strcmp` membandingkan kode karakter, jadi semua huruf besar diurutkan
sebelum semua huruf kecil (Bab 14): `Zoe` datang sebelum `ana`.

## Menyusun teks di sebuah offset

Bab 14 menggabungkan string dengan `snprintf(dst, sizeof(dst), "%s%s",
a, b)`, yang menulis seluruh hasilnya sekaligus. Untuk menambahkan
potongan satu per satu di dalam loop, program perlu menulis di ujung
teks yang sudah ada. Dengan pointer itu adalah `buf + len`: alamat
`'\0'` sesudah `len` karakter. Tempat yang tersisa dari situ adalah
`sizeof(buf) - len`:

```c
snprintf(buf + len, sizeof(buf) - len, " %s", word);
```

`snprintf` mengembalikan berapa karakter yang **ingin** ditulisnya,
tanpa menghitung `'\0'`. Kalau angka itu paling sedikit sama dengan
tempat yang tersisa, potongannya tidak muat dan terpotong. Ini
`exercises/28/09-append.c`:

```c
// Chapter 28 example: build a line piece by piece with snprintf at an
// offset. out + *len is where the next piece goes, size - *len is the
// room left.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/28/09-append.c
// Run:     ./append

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Adds a space and word to out, which holds *len characters, and
// updates *len. Returns false, and leaves out as it was, when the
// word does not fit.
bool append_word(char *out, size_t size, size_t *len, const char *word) {
    int written = snprintf(out + *len, size - *len, " %s", word);
    if (written < 0 || (size_t) written >= size - *len) {
        out[*len] = '\0';               // cut off the partial word
        return false;
    }
    *len += written;
    return true;
}

int main(void) {
    const char *items[] = {"rope", "lamp", "map", "bread", "compass", "torch"};
    size_t count = sizeof(items) / sizeof(items[0]);
    char line[32] = "Bag:";
    size_t len = strlen(line);

    for (size_t i = 0; i < count; i++) {
        if (!append_word(line, sizeof(line), &len, items[i])) {
            printf("No room for %s\n", items[i]);
            break;
        }
    }
    printf("%s (%zu characters)\n", line, len);
    return 0;
}
```

Output:

    No room for compass
    Bag: rope lamp map bread (24 characters)

- **`len`** disimpan oleh pemanggil dan dikirim lewat alamatnya, jadi
  `append_word` bisa memajukannya: pola "pointer ke jumlah" dari Bab 26.
- **`written < 0`** adalah `snprintf` melaporkan error, yang tidak
  terjadi dengan `%s` tapi tidak ada ruginya diperiksa. Cast di
  `(size_t) written` aman sesudah pemeriksaan itu.
- **Kalau gagal**, potongan yang terpotong dibuang dengan menulis
  `'\0'` kembali di `len`, jadi barisnya hanya berisi kata yang utuh.
  `" compass"` butuh 8 karakter ditambah `'\0'`, dan hanya tersisa
  32 - 24 = 8 tempat.
- **`len` disimpan**, tidak dicari ulang dengan `strlen` setiap kali.
  Keduanya benar; menyimpannya menghindari membaca seluruh baris lagi
  untuk setiap kata.

Tanpa pemeriksaan, `len` akan tumbuh melewati `sizeof(buf)` sesudah
sebuah potongan terpotong, dan `sizeof(buf) - len` akan berputar menjadi
`size_t` yang sangat besar: `snprintf` berikutnya akan menulis jauh
melewati ujung array.

## PR

File PR ada di `exercises/28/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Ganti bagian `TODO` dengan kodemu sendiri.

::: homework
### Soal 1 — Panjang dengan pointer

Buka `exercises/28/homework/01-pointer-length.c`. Tulis
`size_t text_length(const char *text)`, yang menggeser pointer sampai
`'\0'` dan mengembalikan panjangnya lewat pengurangan pointer, dan
`const char *skip_spaces(const char *text)`, yang mengembalikan pointer
ke karakter pertama yang bukan spasi. Jangan pakai `strlen` maupun
indeks:

    [hello] length 5
    [   two words] length 12, without leading spaces: [two words]
    [    ] length 4, without leading spaces: []

### Soal 2 — Ekstensi file

Buka `exercises/28/homework/02-extension.c`. Tulis
`const char *extension(const char *filename)`, yang mengembalikan teks
sesudah `.` terakhir, atau string kosong kalau tidak ada `.` atau kalau
satu-satunya `.` adalah karakter pertama. Jangan pernah mengembalikan
`NULL`:

    notes.txt -> [txt]
    archive.tar.gz -> [gz]
    README -> []
    .bashrc -> []
    photo. -> []

### Soal 3 — Menghitung kata

Buka `exercises/28/homework/03-count-word.c`. Tulis
`size_t count_occurrences(const char *text, const char *word)` dengan
`strstr`. Temuan tidak boleh tumpang tindih, dan kata kosong dihitung 0:

    "the": 3
    "at": 4
    "dog": 0
    "": 0
    "aa" in "aaaaa": 2

### Soal 4 — Baris pengaturan

Buka `exercises/28/homework/04-settings.c`. Pecah
`name=Budi;level=3;class=mage;;color;home=Bandung` di setiap `;` tanpa
`strtok` dan tanpa mengubahnya. Cetak setiap field `key=value` sebagai
`key -> value`, lewati field kosong, dan cetak `no value: ` untuk field
tanpa `=`:

    name -> Budi
    level -> 3
    class -> mage
    no value: color
    home -> Bandung

### Tantangan — Mengurutkan kata

Buka `exercises/28/homework/05-sort-words.c`. Baca satu baris, pecah
menjadi kata di tempat dengan menulis `'\0'` di atas spasinya, dan
simpan pointer ke awal setiap kata di `char *words[20]`. Beberapa spasi
berurutan tidak menghasilkan kata kosong. Urutkan pointer-nya dengan
`qsort`:

    Line: the quick brown fox jumps over the lazy dog
    9 words: brown dog fox jumps lazy over quick the the
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](28-strings-and-pointers-solutions.html).
