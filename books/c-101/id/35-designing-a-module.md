# 35. Merancang modul kecil

Bab 25 memecah program menjadi sebuah header dan sebuah file `.c`, dan
menyebut pasangan itu modul. Sejak itu, datanya makin besar: struct
yang memiliki memori heap (Bab 32), list dan antrean (Bab 34). Setiap
program sejauh ini mendefinisikan struct-nya di bagian atas satu file
yang memakainya, dan `main` bisa menjangkau member mana pun. Bab ini
menaruh struktur data seperti itu di balik sebuah header, sehingga
sisa program hanya bisa memakainya lewat fungsi-fungsinya.

Bab ini membahas:

1. Apa yang dijanjikan sebuah modul, dan merancang interface sebelum
   kodenya.
2. Tipe opaque: struct yang bisa ditunjuk oleh file lain tapi tidak
   bisa dibuka.
3. Pasangan constructor dan destructor.
4. Melaporkan keberhasilan dengan `bool` dan mengembalikan hasil lewat
   pointer.
5. `const` di interface.
6. Mendokumentasikan setiap fungsi di header.
7. Men-test modul dengan program test kecil, `assert` dan
   AddressSanitizer.
8. Modul kedua: buffer teks yang bisa membesar.

Contoh-contohnya ada di `exercises/35/`. Setiap contoh adalah folder
dengan beberapa file, seperti di Bab 25.

## Apa yang dijanjikan sebuah modul

Sebuah modul punya dua sisi:

- **Interface**: header-nya. Ia mengatakan apa yang ditawarkan modul:
  tipe, fungsi, parameternya, dan apa yang dilakukan setiap fungsi.
  Inilah yang dilihat file lain.
- **Implementasi**: file `.c`-nya. Ia mengatakan bagaimana: member
  struct, loop, pemanggilan `malloc`, fungsi pembantu yang privat.

Program yang memakai modul hanya bergantung pada interface-nya. Selama
header-nya tetap sama, file `.c` boleh berubah total, misalnya dari
array menjadi linked list, dan tidak ada file lain yang perlu berubah.
Itulah alasan untuk memisahkan keduanya, dan alasan untuk memutuskan
interface lebih dulu. Sebelum menulis kode apa pun, jawab
pertanyaan-pertanyaan ini untuk setiap fungsi:

- **Apa yang dilakukannya?** Satu kalimat. Kalau butuh kata "dan",
  mungkin itu dua fungsi.
- **Apa yang dibutuhkannya, dan apa yang diubahnya?** Parameternya, dan
  mana yang hanya dibaca.
- **Apa yang dikembalikannya?** Sebuah nilai, sebuah pointer, atau
  `bool` untuk keberhasilan.
- **Apa yang bisa salah?** Memori tidak cukup, struktur yang kosong,
  nama yang tidak ada. Dan apa yang terjadi kalau begitu: apakah
  fungsinya mengubah sesuatu?
- **Siapa pemilik memorinya?** Siapa yang membebaskan apa yang
  dikembalikan fungsi, dan berapa lama pointer yang dikembalikan tetap
  berlaku.

Jawaban-jawabannya menjadi header. Lalu tulis program pendek yang
memakai header itu, seolah-olah modulnya sudah ada. Kalau program itu
canggung ditulis, interface-nya salah, dan mengubahnya sekarang tidak
memakan biaya apa pun.

## Interface sebuah stack

Contoh pertama adalah **stack** berisi `int`: daftar tempat nilai
ditambahkan dan diambil di ujung yang sama, yaitu **puncak**, seperti
tumpukan piring. Nilai terakhir yang di-push adalah yang pertama
di-pop. Operasinya:

- **push** menaruh nilai di puncak,
- **pop** mengambil nilai di puncak dan mengembalikannya,
- **peek** melihat nilai di puncak dan membiarkannya di sana,
- **count** mengatakan ada berapa nilai.

Inilah jawaban pertanyaan-pertanyaan di atas, sebagai header,
`exercises/35/01-stack/stack.h`:

```c
// Chapter 35 example: the interface of the stack module. A stack hands
// values back in reverse order: the last value pushed is the first one
// popped. Callers see only what is in this file; struct stack is
// defined in stack.c.

#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

struct stack;

// Returns a new, empty stack, or NULL when there is not enough memory.
// The caller must free it with stack_free.
struct stack *stack_new(void);

// Frees the stack and every value in it. Accepts NULL.
void stack_free(struct stack *s);

// Puts value on top of the stack. Returns false, and changes nothing,
// when there is not enough memory.
bool stack_push(struct stack *s, int value);

// Takes the top value off the stack and stores it in *value. Returns
// false, and changes nothing, when the stack is empty.
bool stack_pop(struct stack *s, int *value);

// Stores the top value in *value and leaves it on the stack. Returns
// false, and changes nothing, when the stack is empty.
bool stack_peek(const struct stack *s, int *value);

// Returns the number of values on the stack.
size_t stack_count(const struct stack *s);

#endif
```

Bacalah seperti pemakai modul membacanya. Tanpa melihat file lain,
kamu bisa tahu cara membuat stack, cara membebaskannya, apa yang
dilakukan setiap pemanggilan, dan apa yang terjadi kalau stack-nya
kosong atau memorinya habis. Sisa bab ini membahasnya baris demi baris.

## Tipe opaque

Satu baris di header ini baru:

```c
struct stack;
```

Ini adalah **deklarasi** tipe struct tanpa member-nya, sama seperti
prototype adalah deklarasi fungsi tanpa badannya. Ia mengatakan "ada
tipe bernama `struct stack`" dan tidak lebih. Selama member-nya belum
diketahui, tipe itu disebut **tidak lengkap** (incomplete). Member-nya
ada di `stack.c`:

```c
struct stack {
    int *values;        // owned by the stack; NULL until the first push
    size_t count;
    size_t capacity;
};
```

Hanya `stack.c` yang berisi definisi ini, jadi hanya `stack.c` yang tahu
isi sebuah stack. Setiap file lain hanya tahu namanya. Struct yang
dipakai seperti ini disebut **tipe opaque** (tidak tembus pandang):
file lain bisa memegang pointer ke struct itu dan mengirim pointer itu
ke fungsi-fungsinya, tapi tidak bisa melihat ke dalamnya.

Pointer ke tipe yang tidak lengkap boleh, karena setiap pointer struct
berukuran sama; compiler tidak butuh member-nya untuk menyimpan sebuah
alamat. Semua hal lain butuh member-nya, dan GCC menolak. Tambahkan
baris ini ke `main` di `exercises/35/01-stack/main.c`, tepat sesudah
pemeriksaan `NULL`:

```c
    printf("%zu\n", numbers->count);
```

lalu compile:

    exercises/35/01-stack/main.c: In function 'main':
    exercises/35/01-stack/main.c:20:28: error: invalid use of undefined type 'struct stack'
       20 |     printf("%zu\n", numbers->count);
          |                            ^~

"Undefined type" berarti tipe itu tidak punya member di file ini.
`main.c` tidak bisa membaca `count`, jadi juga tidak bisa mengubahnya.
Variabel bertipe struct itu sendiri juga gagal, karena compiler tidak
tahu berapa byte yang dibutuhkannya. Dengan `struct stack local;` di
awal `main`:

    exercises/35/01-stack/main.c: In function 'main':
    exercises/35/01-stack/main.c:15:18: error: storage size of 'local' isn't known
       15 |     struct stack local;
          |                  ^~~~~

dan `sizeof(struct stack)` memberi `invalid application of 'sizeof' to
incomplete type 'struct stack'`. Jadi pemanggil sama sekali tidak bisa
membuat stack sendiri. Ia harus meminta ke modul, dengan `stack_new`,
dan memakai pointer yang diterimanya.

Apa untungnya? Aturan stack dijaga di satu tempat. `count` selalu
jumlah nilai, `capacity` ukuran bloknya, dan `count` tidak pernah
melebihi `capacity`. Hanya fungsi-fungsi di `stack.c` yang mengubahnya,
jadi kalau sebuah aturan dilanggar, bug-nya ada di `stack.c`, file
sepanjang 80 baris, bukan di sembarang tempat di program. Dan `stack.c`
bisa mengubah cara menyimpan nilainya, misalnya menjadi linked list
dari Bab 34, tanpa satu perubahan pun di `main.c`.

Harganya kecil tapi nyata: setiap stack ada di heap, setiap akses
adalah pemanggilan fungsi, dan pemanggil tidak bisa menyalin stack
dengan `=`.

Kamu sudah pernah memakai tipe opaque. Bab 33 menunjukkan bahwa `FILE`
dari `<stdio.h>` adalah typedef untuk sebuah struct; program selalu
hanya memakai `FILE *`. Bab 36 membuka file dengan `fopen`, yang
mengembalikan `FILE *`, dan menutupnya dengan `fclose`: sebuah
constructor dan sebuah destructor, seperti di bawah.

::: note
Tidak setiap struct harus opaque. Struct kecil berisi nilai biasa yang
diisi dan dibaca sendiri oleh pemanggil, seperti `struct date` atau
`struct point`, tidak mendapat apa-apa dengan disembunyikan, dan lebih
mudah dipakai kalau tidak. Sembunyikan struct kalau ia memiliki memori
atau punya aturan yang harus dijaga member-nya, seperti stack ini.
Proyek Inventaris sesudah bab ini melakukan keduanya: inventarisnya
opaque, dan barang-barang di dalamnya adalah struct yang terlihat dan
bisa dibaca pemanggil.
:::

## Constructor dan destructor

Karena pemanggil tidak bisa membuat stack, modulnya yang membuatkan.
Fungsi yang membuat dan menyiapkan sebuah nilai disebut
**constructor**, dan fungsi yang membebaskannya **destructor**. Mereka
datang berpasangan, dinamai dengan prefix modul ditambah `_new` dan
`_free`, seperti di Bab 32:

```c
struct stack *stack_new(void) {
    struct stack *s = malloc(sizeof *s);
    if (s == NULL) {
        return NULL;
    }
    s->values = NULL;
    s->count = 0;
    s->capacity = 0;
    return s;
}

void stack_free(struct stack *s) {
    if (s == NULL) {
        return;
    }
    free(s->values);
    free(s);
}
```

- **`stack_new` mengisi setiap member.** Stack yang dikembalikannya
  valid dan kosong. Blok nilainya belum dibuat sampai push pertama;
  `NULL` dengan kapasitas 0 adalah keadaan yang valid.
- **`stack_new` mengembalikan `NULL` kalau gagal**, dan komentarnya di
  header mengatakan begitu, juga bahwa pemanggil harus membebaskan
  hasilnya dengan `stack_free`, bukan dengan `free`. `free(numbers)`
  biasa akan membocorkan blok nilainya, dan pemanggil tidak bisa
  melihat bahwa blok itu ada.
- **`stack_free` menerima `NULL`**, seperti `free`. Kode pembersihan
  lalu bisa membebaskan semua yang dimilikinya tanpa memeriksa setiap
  pointer dulu.

## Berhasil, gagal dan hasil

`stack_pop` punya dua hal untuk dikatakan: apakah ada nilai, dan nilai
yang mana. Nilai kembalian hanya bisa membawa salah satunya. Bab 26
punya jawabannya, dan buku ini memakainya sejak itu: **kembalikan
`bool` untuk keberhasilan, dan kembalikan hasilnya lewat pointer.**

```c
bool stack_pop(struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    s->count--;
    *value = s->values[s->count];
    return true;
}
```

Pemanggil mengirim alamat variabelnya sendiri:

```c
    int value = 0;
    while (stack_pop(numbers, &value)) {
        printf(" %d", value);
    }
```

Nilai khusus seperti `-1` untuk "kosong" tidak bisa dipakai di sini:
stack berisi `int` bisa menyimpan `-1`. Setiap `int` adalah nilai yang
sah, jadi kegagalan harus dikatakan dengan cara lain.

Header-nya menjanjikan satu hal lagi: kalau gagal, fungsinya **tidak
mengubah apa pun**. `stack_pop` pada stack kosong tidak menyentuh
`*value`, dan `stack_push` tanpa memori membiarkan stack-nya seperti
semula. Pemanggil lalu bisa langsung melanjutkan, atau melaporkan
error-nya, tanpa harus memperbaiki apa pun. Setiap fungsi di buku ini
yang mengembalikan `false` menepati janji itu, dan komentarnya
mengatakannya.

## `const` di interface

Parameter fungsi-fungsi stack ada dua jenis:

```c
bool stack_push(struct stack *s, int value);            // changes the stack
size_t stack_count(const struct stack *s);              // only reads it
```

`const struct stack *` adalah janji dari Bab 32: fungsi ini tidak
mengubah stack-nya. Di header, janji itu penting bagi pemanggil. Fungsi
yang hanya punya `const struct stack *` tetap bisa memanggil
`stack_count` dan `stack_peek`, tapi tidak `stack_push`.

Kalau `const` tidak ditulis di tempat yang seharusnya, masalahnya
muncul di kode pemanggil, bukan di modul. Misalkan `stack.h`
mendeklarasikan `size_t stack_count(struct stack *s);`, dan sebuah
program punya fungsi pembantu ini, yang hanya membaca:

```c
// Prints how many numbers the stack holds. It only reads the stack.
static void print_size(const struct stack *s) {
    printf("%zu numbers\n", stack_count(s));
}
```

GCC lalu memberi warning di pemanggil:

    exercises/35/01-stack/main.c: In function 'print_size':
    exercises/35/01-stack/main.c:16:41: warning: passing argument 1 of 'stack_count' discards 'const' qualifier from pointer target type [-Wdiscarded-qualifiers]
       16 |     printf("%zu numbers\n", stack_count(s));
          |                                         ^
    In file included from exercises/35/01-stack/main.c:12:
    exercises/35/01-stack/stack.h:34:34: note: expected 'struct stack *' but argument is of type 'const struct stack *'
       34 | size_t stack_count(struct stack *s);
          |                    ~~~~~~~~~~~~~~^

Pemanggilnya sudah melakukan semuanya dengan benar, dan diberi tahu
bahwa stack yang hanya-baca mungkin diubah. Jalan keluarnya hanya
membuang `const` miliknya sendiri atau mengabaikan warning-nya. Jadi
putuskan untuk setiap parameter pointer saat menulis header: kalau
fungsinya hanya membaca, tulis `const`. Begitu juga untuk teks:
`const char *` untuk teks yang hanya dibaca fungsinya, seperti di
setiap bab sejak Bab 28.

## Mendokumentasikan header

Header adalah satu-satunya file yang dibaca sebagian besar pemakai
modul, jadi setiap fungsi di dalamnya mendapat komentar pendek di atas
prototype-nya. Lihat `stack.h` lagi; setiap komentar menjawab
pertanyaan-pertanyaan dari awal bab yang berlaku:

- **Apa yang dilakukannya**, dalam satu kalimat: "Puts value on top of
  the stack."
- **Apa yang dikembalikannya**, dan apa arti `false` atau `NULL`.
- **Apa yang terjadi kalau gagal**: "Returns false, and changes
  nothing, when the stack is empty."
- **Siapa yang membebaskan**: "The caller must free it with
  stack_free."
- **Kasus tepi yang mungkin ditanyakan pemanggil**: "Accepts NULL."

Komentarnya mengatakan *apa*, bukan *bagaimana*. "Uses realloc to
double the capacity" tempatnya di `stack.c`, kalau perlu ditulis sama
sekali: pemanggil tidak perlu tahu, dan kalimat itu tidak lagi benar
ketika implementasinya berubah. Bagian atas header mengatakan untuk apa
modul itu, dan di mana struct-nya didefinisikan.

## Implementasinya

Ini `exercises/35/01-stack/stack.c`:

```c
// Chapter 35 example: the stack module. struct stack is defined here and
// nowhere else, so only this file can reach its members.

#include <stdbool.h>
#include <stdlib.h>

#include "stack.h"

struct stack {
    int *values;        // owned by the stack; NULL until the first push
    size_t count;
    size_t capacity;
};

struct stack *stack_new(void) {
    struct stack *s = malloc(sizeof *s);
    if (s == NULL) {
        return NULL;
    }
    s->values = NULL;
    s->count = 0;
    s->capacity = 0;
    return s;
}

void stack_free(struct stack *s) {
    if (s == NULL) {
        return;
    }
    free(s->values);
    free(s);
}

// Makes room for at least one more value: 4 at first, then twice as
// many. Returns false, and changes nothing, when there is not enough
// memory.
static bool grow(struct stack *s) {
    size_t new_capacity = 4;
    if (s->capacity > 0) {
        new_capacity = s->capacity * 2;
    }
    int *bigger = realloc(s->values, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    s->values = bigger;
    s->capacity = new_capacity;
    return true;
}

bool stack_push(struct stack *s, int value) {
    if (s->count == s->capacity) {
        if (!grow(s)) {
            return false;
        }
    }
    s->values[s->count] = value;
    s->count++;
    return true;
}

bool stack_pop(struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    s->count--;
    *value = s->values[s->count];
    return true;
}

bool stack_peek(const struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    *value = s->values[s->count - 1];
    return true;
}

size_t stack_count(const struct stack *s) {
    return s->count;
}
```

- **Ia meng-include header-nya sendiri**, supaya compiler mencocokkan
  setiap definisi dengan prototype-nya (Bab 25).
- **Struct-nya didefinisikan di atas**, sebelum fungsi pertama yang
  memakai member-nya.
- **`grow` adalah `static`.** Ia fungsi pembantu yang hanya dibutuhkan
  `stack_push`. Ia tidak ada di header, dan `static` menyembunyikannya
  dari linker, jadi modul lain boleh punya `grow`-nya sendiri (Bab 25).
  Cara kerjanya seperti `list_append` di Bab 32: mulai dengan 4,
  gandakan, dan `realloc` ke `bigger` supaya blok lama tidak hilang
  kalau gagal.
- **Setiap nama publik diawali `stack_`.** Program yang memakai lima
  modul punya lima kelompok fungsi, dan prefix-nya memberi tahu pembaca
  `main.c` modul mana pemilik setiap pemanggilan. Fungsi pembantu
  privat bernama pendek, karena hanya terlihat di dalam file-nya.
- **Fungsi-fungsinya memercayai pointer-nya.** `stack_push(NULL, 1)`
  akan crash. Header-nya tidak mengatakan bahwa `NULL` diterima,
  kecuali untuk `stack_free`, jadi mengirimnya adalah kesalahan
  pemanggil. Memeriksa setiap pointer di setiap fungsi memang bisa,
  tapi lalu setiap fungsi butuh cara untuk melaporkannya, dan kodenya
  jadi dua kali lipat. Bab 38 kembali ke pertanyaan error mana yang
  sebaiknya diperiksa sebuah fungsi.

## Memakai modulnya

`exercises/35/01-stack/main.c` membaca bilangan bulat dan mencetaknya
terbalik, hal yang memang alami bagi stack:

```c
// Chapter 35 example: a program that uses the stack module. It reads
// whole numbers until the end of input and prints them in reverse
// order. main.c knows only stack.h: it holds a pointer to a stack and
// calls the functions, and never reaches inside.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o stack exercises/35/01-stack/main.c exercises/35/01-stack/stack.c
// Run:     ./stack
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <string.h>

#include "stack.h"

int main(void) {
    struct stack *numbers = stack_new();
    if (numbers == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    char line[50] = "";
    while (fgets(line, sizeof line, stdin) != NULL) {
        int n = 0;
        if (sscanf(line, "%d", &n) != 1) {
            line[strcspn(line, "\n")] = '\0';
            printf("Skipping '%s'.\n", line);
            continue;
        }
        if (!stack_push(numbers, n)) {
            puts("Not enough memory.");
            stack_free(numbers);
            return 1;
        }
    }

    int top = 0;
    if (stack_peek(numbers, &top)) {
        printf("%zu numbers, the last one was %d.\n", stack_count(numbers), top);
    }

    printf("In reverse:");
    int value = 0;
    while (stack_pop(numbers, &value)) {
        printf(" %d", value);
    }
    printf("\n");

    stack_free(numbers);
    return 0;
}
```

Compile kedua file `.c`, seperti di Bab 25:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o stack exercises/35/01-stack/main.c exercises/35/01-stack/stack.c
printf '3\n1\n4\nfive\n1\n5\n' | ./stack
```

Output:

    Skipping 'five'.
    5 numbers, the last one was 5.
    In reverse: 5 1 4 1 3

`main.c` punya satu pointer, `numbers`, dan memanggil lima fungsi. Ia
tidak tahu apakah nilainya ada di array atau di list, dan tidak punya
cara untuk membuat `count` tidak cocok dengan nilainya.

::: try-this
Tambahkan `void stack_clear(struct stack *s)` ke modul ini: ia
menghapus setiap nilai dan menyimpan memorinya untuk nanti. Tulis
komentar dan prototype-nya di `stack.h` dulu, lalu fungsinya di
`stack.c`. Panggil di `main.c` sesudah mencetak bilangan-bilangannya,
dan cetak `stack_count` lagi. Member mana yang diubahnya, dan mana yang
dibiarkannya?
:::

## Men-test modulnya

Sebuah modul bisa di-test sendiri, tanpa program yang menjadi alasan
ia ditulis: program kedua dengan `main`-nya sendiri memanggil
fungsi-fungsinya dan memeriksa hasilnya. **Program test** ini
di-compile dengan file `.c` modulnya sebagai ganti `main.c`. Untuk
pemeriksaannya ia memakai `assert`, dari `<assert.h>`:

```c
assert(stack_count(s) == 3);
```

`assert` menerima sebuah kondisi. Kalau benar, tidak terjadi apa-apa.
Kalau salah, program mencetak file, baris, fungsi dan kondisinya, lalu
langsung berhenti. Ini `exercises/35/01-stack/test_stack.c`:

```c
// Chapter 35 example: tests for the stack module. Each test uses the
// stack only through stack.h, and assert stops the program at the first
// check that fails. Build it with stack.c instead of main.c.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/35/01-stack/test_stack.c exercises/35/01-stack/stack.c
// Run:     ./test-stack

#include <assert.h>
#include <stdio.h>

#include "stack.h"

static void test_new_stack_is_empty(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    assert(stack_count(s) == 0);

    int value = 99;
    assert(!stack_pop(s, &value));
    assert(!stack_peek(s, &value));
    assert(value == 99);            // a failed pop leaves value alone
    stack_free(s);
}

static void test_last_in_first_out(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    assert(stack_push(s, 10));
    assert(stack_push(s, 20));
    assert(stack_push(s, 30));
    assert(stack_count(s) == 3);

    int value = 0;
    assert(stack_peek(s, &value));
    assert(value == 30);
    assert(stack_count(s) == 3);    // peek does not take it off

    assert(stack_pop(s, &value));
    assert(value == 30);
    assert(stack_pop(s, &value));
    assert(value == 20);
    assert(stack_pop(s, &value));
    assert(value == 10);
    assert(!stack_pop(s, &value));
    assert(stack_count(s) == 0);
    stack_free(s);
}

static void test_many_values(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    for (int i = 0; i < 1000; i++) {
        assert(stack_push(s, i));
    }
    assert(stack_count(s) == 1000);

    int value = 0;
    for (int i = 999; i >= 0; i--) {
        assert(stack_pop(s, &value));
        assert(value == i);
    }
    assert(stack_count(s) == 0);
    stack_free(s);
}

static void test_free_null(void) {
    stack_free(NULL);
}

int main(void) {
    test_new_stack_is_empty();
    test_last_in_first_out();
    test_many_values();
    test_free_null();
    puts("All stack tests passed.");
    return 0;
}
```

- **Satu fungsi per perilaku**, dinamai menurut apa yang diperiksanya.
  Kalau sebuah test gagal, namanya mengatakan apa yang rusak.
- **Setiap test membuat stack-nya sendiri** dan membebaskannya, jadi
  test-test-nya tidak saling bergantung.
- **Kasus tepi punya test sendiri**: stack kosong, pop satu nilai
  terlalu banyak, pop gagal yang harus membiarkan `value`, cukup banyak
  nilai supaya `grow` berjalan beberapa kali, dan `stack_free(NULL)`.
- **Test-nya hanya memakai header.** Ia men-test apa yang dijanjikan
  modul, bukan cara modul dibuat, jadi tetap berlaku ketika `stack.c`
  berubah.

Compile dengan `-g -fsanitize=address` (Bab 30), supaya setiap kali
test dijalankan juga menjadi pemeriksaan memori:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/35/01-stack/test_stack.c exercises/35/01-stack/stack.c
./test-stack
```

Output:

    All stack tests passed.

Tidak ada `assert` yang gagal, dan AddressSanitizer tidak menemukan
akses yang salah atau kebocoran. Untuk melihat test yang gagal, rusak
`stack_pop` di `stack.c`: ganti dua baris tengahnya dengan
`*value = s->values[s->count - 1];`, sehingga ia membaca nilai puncak
tapi tidak pernah mengambilnya. Compile dan jalankan test-nya lagi:

```bash
./test-stack
```

Output:

    test-stack: exercises/35/01-stack/test_stack.c:40: test_last_in_first_out: Assertion `value == 20' failed.
    Aborted

Pop pertama memberi 30, dengan benar. Pop kedua memberi 30 lagi, dan
pemeriksaan di baris 40 menghentikan program. `Aborted` berasal dari
shell: `assert` yang gagal mengakhiri program dengan sebuah sinyal,
jadi exit status-nya bukan 0, dan beberapa shell menambahkan
`(core dumped)`. Kembalikan kedua baris tadi.

::: warn
`assert` bisa dimatikan: di-compile dengan `-DNDEBUG`, setiap `assert`
di program hilang, beserta kondisinya. Banyak proyek melakukan itu
untuk program yang sudah jadi. Jadi jangan pernah menaruh pekerjaan
yang dibutuhkan program di dalam `assert` di kode program.
`assert(stack_push(s, 10));` boleh di program test, yang tidak pernah
di-build dengan cara itu; di `main.c`, tulis `if (!stack_push(s, 10))`
dan tangani kegagalannya.
:::

`assert` adalah alat test yang paling kecil. Bab 39 membahas testing
dengan benar: test yang melaporkan setiap kegagalan alih-alih berhenti
di yang pertama, men-test jalur error, dan apa yang perlu di-test sama
sekali. Untuk sekarang, satu program test per modul dengan satu fungsi
per perilaku, dijalankan di bawah AddressSanitizer setiap kali ada
perubahan, sudah menangkap sebagian besar kesalahan.

::: try-this
Tulis test untuk fungsi `stack_clear` dari Coba ini sebelumnya: push
tiga nilai, clear, periksa bahwa count-nya 0 dan pop gagal, lalu push
lagi dan pop. Jalankan di bawah AddressSanitizer.
:::

## Modul kedua: buffer teks

Teks yang tumbuh sepotong demi sepotong, seperti satu baris yang
disusun dari banyak bagian, butuh kehati-hatian yang sama setiap kali:
blok di heap, panjang, kapasitas, `realloc`, dan `'\0'` di akhir. Itu
calon yang bagus untuk sebuah modul. Ini
`exercises/35/02-textbuf/textbuf.h`:

```c
// Chapter 35 example: the interface of the textbuf module, a piece of
// text that grows as you append to it. struct textbuf is defined in
// textbuf.c.

#ifndef TEXTBUF_H
#define TEXTBUF_H

#include <stdbool.h>
#include <stddef.h>

struct textbuf;

// Returns a new, empty text buffer, or NULL when there is not enough
// memory. The caller must free it with textbuf_free.
struct textbuf *textbuf_new(void);

// Frees the buffer and its text. Accepts NULL.
void textbuf_free(struct textbuf *b);

// Adds a copy of text at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool textbuf_append(struct textbuf *b, const char *text);

// Adds one character at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool textbuf_append_char(struct textbuf *b, char c);

// Returns the text so far, "" when it is empty; never NULL. The text
// belongs to the buffer: do not free it, and do not use the pointer
// after the next call that changes or frees the buffer.
const char *textbuf_text(const struct textbuf *b);

// Returns the length of the text, without the '\0'.
size_t textbuf_length(const struct textbuf *b);

// Makes the text empty again. Keeps the memory for the next appends.
void textbuf_clear(struct textbuf *b);

#endif
```

Keputusan-keputusan interface-nya:

- **`textbuf_text` mengembalikan pointer ke dalam buffer, bukan
  salinan.** Salinan lebih aman, tapi pemanggil harus membebaskan
  setiap salinan, dan sebagian besar pemanggil hanya ingin mencetak
  teksnya. Jadi komentarnya menyebutkan aturannya: teksnya milik
  buffer, dan pointer-nya hanya berlaku sampai perubahan berikutnya.
  Sebuah append bisa me-`realloc` bloknya dan memindahkannya, sehingga
  pointer lama menunjuk ke memori yang sudah tidak berlaku, masalah yang
  sama dengan pointer ke dalam array yang bisa membesar di Bab 30.
- **Teksnya tidak pernah `NULL`.** Buffer kosong memberi `""`, jadi
  pemanggil selalu bisa mengirim hasilnya ke `printf` atau `strlen`.
  Itulah sebabnya `textbuf_new` langsung membuat blok kecil.
- **Dua fungsi append**, satu untuk string dan satu untuk satu karakter.
  Keduanya mengembalikan `false` tanpa mengubah apa pun kalau memorinya
  habis.
- **`textbuf_clear` menyimpan memorinya.** Buffer yang dipakai ulang
  untuk setiap baris tidak perlu membesar lagi setiap kali.

Implementasinya, `exercises/35/02-textbuf/textbuf.c`:

```c
// Chapter 35 example: the textbuf module. The text is kept in a heap
// block that always ends with '\0', so textbuf_text can hand it out as
// a string at any time.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "textbuf.h"

struct textbuf {
    char *text;         // owned by the buffer; always ends with '\0'
    size_t length;      // characters before the '\0'
    size_t capacity;    // size of the block, '\0' included
};

struct textbuf *textbuf_new(void) {
    struct textbuf *b = malloc(sizeof *b);
    if (b == NULL) {
        return NULL;
    }
    b->capacity = 16;
    b->text = malloc(b->capacity);
    if (b->text == NULL) {
        free(b);
        return NULL;
    }
    b->text[0] = '\0';
    b->length = 0;
    return b;
}

void textbuf_free(struct textbuf *b) {
    if (b == NULL) {
        return;
    }
    free(b->text);
    free(b);
}

// Makes sure the block has room for extra more characters and the
// '\0', doubling the capacity until it fits. Returns false, and changes
// nothing, when there is not enough memory.
static bool make_room(struct textbuf *b, size_t extra) {
    size_t needed = b->length + extra + 1;
    if (needed <= b->capacity) {
        return true;
    }
    size_t new_capacity = b->capacity;
    while (new_capacity < needed) {
        new_capacity *= 2;
    }
    char *bigger = realloc(b->text, new_capacity);
    if (bigger == NULL) {
        return false;
    }
    b->text = bigger;
    b->capacity = new_capacity;
    return true;
}

bool textbuf_append(struct textbuf *b, const char *text) {
    size_t extra = strlen(text);
    if (!make_room(b, extra)) {
        return false;
    }
    memcpy(b->text + b->length, text, extra + 1);
    b->length += extra;
    return true;
}

bool textbuf_append_char(struct textbuf *b, char c) {
    if (!make_room(b, 1)) {
        return false;
    }
    b->text[b->length] = c;
    b->length++;
    b->text[b->length] = '\0';
    return true;
}

const char *textbuf_text(const struct textbuf *b) {
    return b->text;
}

size_t textbuf_length(const struct textbuf *b) {
    return b->length;
}

void textbuf_clear(struct textbuf *b) {
    b->length = 0;
    b->text[0] = '\0';
}
```

- **`textbuf_new` membuat dua blok**, dan kalau `malloc` kedua gagal,
  ia membebaskan yang pertama sebelum mengembalikan `NULL`. Constructor
  tidak boleh bocor ketika gagal.
- **`make_room`** adalah satu-satunya tempat buffer membesar. Ia
  menggandakan kapasitas sampai teks, karakter-karakter baru dan
  `'\0'` muat, jadi satu append yang panjang memperbesar blok sekali
  saja, bukan sekali per penggandaan.
- **`memcpy` menyalin `extra + 1` byte**: teks baru dan `'\0'`-nya.
  Teksnya diakhiri `'\0'` sesudah setiap fungsi, dan aturan itulah yang
  membuat `textbuf_text` bisa menyerahkannya apa adanya.

`exercises/35/02-textbuf/main.c` menggabungkan baris-baris yang
dibacanya dengan `, ` dan memberi garis bawah pada hasilnya:

```c
// Chapter 35 example: a program that uses the textbuf module. It reads
// lines until the end of input and joins the non-empty ones into one
// line with ", " between them, then underlines it with '=' characters.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o textbuf exercises/35/02-textbuf/main.c exercises/35/02-textbuf/textbuf.c
// Run:     ./textbuf
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "textbuf.h"

int main(void) {
    struct textbuf *joined = textbuf_new();
    struct textbuf *line_of_marks = textbuf_new();
    if (joined == NULL || line_of_marks == NULL) {
        puts("Not enough memory.");
        textbuf_free(joined);
        textbuf_free(line_of_marks);
        return 1;
    }

    bool ok = true;
    int parts = 0;
    char line[50] = "";
    while (ok && fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (parts > 0) {
            ok = textbuf_append(joined, ", ");
        }
        if (ok) {
            ok = textbuf_append(joined, line);
        }
        parts++;
    }

    for (size_t i = 0; ok && i < textbuf_length(joined); i++) {
        ok = textbuf_append_char(line_of_marks, '=');
    }

    if (!ok) {
        puts("Not enough memory.");
    } else {
        printf("%d parts, %zu characters:\n", parts, textbuf_length(joined));
        printf("%s\n%s\n", textbuf_text(joined), textbuf_text(line_of_marks));
    }

    textbuf_free(joined);
    textbuf_free(line_of_marks);
    if (!ok) {
        return 1;
    }
    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o textbuf exercises/35/02-textbuf/main.c exercises/35/02-textbuf/textbuf.c
printf 'nasi goreng\nmie ayam\n\nsoto\ngado-gado\nes teh manis\n' | ./textbuf
```

Output:

    5 parts, 52 characters:
    nasi goreng, mie ayam, soto, gado-gado, es teh manis
    ====================================================

Teks gabungannya lebih panjang dari 16 byte yang dipakai `textbuf_new`
di awal, jadi buffer-nya membesar dua kali; `main.c` tidak bisa
mengetahuinya. Setiap kegagalan memori ditangani, dan kedua buffer
dibebaskan di setiap jalur. Tanpa modul ini, `main` akan berisi dua
loop `realloc` dan dua pasang variabel panjang dan kapasitas.

::: try-this
Tulis `test_textbuf.c` di `exercises/35/02-textbuf/` dengan gaya
`test_stack.c`. Test buffer baru (panjang 0, teks `""`), menambahkan
string dan karakter, append yang lebih panjang dari kapasitasnya, dan
`textbuf_clear` yang diikuti append. Compile dengan `textbuf.c` dan
`-g -fsanitize=address`.
:::

## Daftar periksa untuk merancang modul

- Tulis header-nya dulu: tipe, fungsi, dan komentar di setiap fungsi
  yang mengatakan apa yang dilakukannya, apa yang dikembalikannya, apa
  yang terjadi kalau gagal dan siapa yang membebaskan.
- Buat struct-nya opaque kalau ia memiliki memori atau punya aturan
  yang harus dijaga: `struct nama;` di header, member-nya di file
  `.c`. Biarkan struct kecil berisi nilai biasa tetap terlihat.
- Constructor `nama_new` yang mengembalikan `NULL` kalau gagal, dan
  destructor `nama_free` yang menerima `NULL`.
- Fungsi yang bisa gagal mengembalikan `bool`, mengembalikan hasil
  lewat pointer, dan tidak mengubah apa pun kalau gagal.
- `const` di setiap parameter pointer yang hanya dibaca fungsinya.
- Setiap nama publik diawali nama modulnya; setiap fungsi pembantu
  `static`.
- Program test yang hanya memakai header, satu fungsi per perilaku,
  dijalankan di bawah AddressSanitizer.

## PR

Folder PR ada di `exercises/35/homework/`. Setiap soal adalah folder
dengan beberapa file; file yang harus diubah mengatakannya di
baris-baris pertamanya, dan baris `// Compile:` mendaftar setiap file
`.c` yang diberikan ke GCC. Soal 1 sampai 3 bisa di-compile dan
dijalankan apa adanya; Tantangan tidak bisa di-build sampai kamu
menulis kedua file-nya. Test setiap solusi dengan
`-g -fsanitize=address`.

::: homework
### Soal 1 — Kurung

Folder: `exercises/35/homework/01-brackets/`. `stack.h` dan `stack.c`
adalah modul stack dari bab ini. Di `main.c`, pakai modul itu untuk
memeriksa apakah tanda kurung `( ) [ ] { }` di setiap baris input
seimbang: push setiap kurung buka, lalu pop dan bandingkan di setiap
kurung tutup.

```bash
printf '(a[1] + b) * c\n{[}]\nf(x))\nif (a[i] {\n' | ./brackets
```

Output:

    (a[1] + b) * c: balanced
    {[}]: '}' at column 3 does not match '['
    f(x)): ')' at column 5 has no opening bracket
    if (a[i] {: '{' is not closed

### Soal 2 — Sembunyikan struct-nya

Folder: `exercises/35/homework/02-hide-account/`. `main.c` menjangkau
ke dalam `struct account` dan mengubah saldonya sendiri. Buat
struct-nya opaque: pindahkan ke `account.c`, tambahkan `account_owner`,
`account_balance`, `account_deposit` dan `account_withdraw` ke modulnya,
dan ubah `main.c` supaya hanya memakai fungsi. Output-nya harus tetap
sama:

    Ana deposits 500000: balance 500000
    Budi deposits 120000: balance 120000
    Ana withdraws 200000: balance 300000
    Budi cannot withdraw 150000 (balance 120000).
    Budi cannot deposit -5000.
    Total: 420000

### Soal 3 — Test antreannya

Folder: `exercises/35/homework/03-queue-test/`. Modul antrean ini punya
dua bug, dan dua test di `test_queue.c` tetap lolos. Tulis tiga test
yang didaftar di file itu, jalankan di bawah AddressSanitizer, dan
perbaiki setiap bug yang ditemukannya di `queue.c`, sampai programnya
mencetak:

    All queue tests passed.

### Tantangan — Tally

Folder: `exercises/35/homework/04-tally/`. `main.c` dan `test_tally.c`
sudah selesai; keduanya memakai modul yang menghitung berapa kali
setiap teks yang berbeda ditambahkan. Simpulkan interface-nya dari
kedua file itu, tulis `tally.h` dengan komentar di setiap fungsi, dan
tulis `tally.c` dengan `struct tally` yang opaque dan menyimpan salinan
setiap key. Lalu:

```bash
printf 'Ana\nBudi\nAna\nKeiko\n\nBudi\nAna\n' | ./votes
```

Output:

    Ana      3
    Budi     2
    Keiko    1
    6 votes for 3 names

dan `test_tally.c` mencetak `All tally tests passed.` tanpa laporan.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](35-designing-a-module-solutions.html).
