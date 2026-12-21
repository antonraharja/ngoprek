# 33. enum, typedef dan union

Arah di Petualangan Teks pada Bagian 5 adalah angka dari 0 sampai 5,
dan `#define` memberi nama pada jumlah-jumlahnya. Status tugas, jenis
tiket, gerakan di Batu-Gunting-Kertas: masing-masing berupa bilangan
bulat kecil, dan pembacanya harus ingat apa arti 0, 1 dan 2. Struct
(Bab 31 dan 32) mengelompokkan nilai-nilai yang saling terkait; bab ini
menambahkan tiga kata kunci yang bekerja bersamanya:

1. `enum`: tipe untuk sekumpulan kecil nilai yang diberi nama.
2. Enum di `switch`, dan warning yang menemukan `case` yang hilang.
3. Penghitung di akhir enum, dan tabel yang diindeks dengannya.
4. `typedef`: nama kedua untuk sebuah tipe, dan di mana buku ini
   memakainya.
5. `union`: beberapa member di memori yang sama.
6. Tagged union: struct yang menyimpan salah satu dari beberapa jenis
   nilai, dan menyebut jenis yang mana.

Contoh-contohnya ada di `exercises/33/`.

## enum

**Enumerasi**, ditulis dengan `enum`, adalah tipe yang nilai-nilainya
berupa nama yang kamu pilih. Ini `exercises/33/01-enum.c`:

```c
// Chapter 33 example: an enum gives names to a small set of values.
// The names stand for whole numbers: NORTH is 0, EAST 1, and so on.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o enum exercises/33/01-enum.c
// Run:     ./enum

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST };

// Returns the direction after a quarter turn to the right.
enum direction turn_right(enum direction facing) {
    return (facing + 1) % 4;
}

int main(void) {
    enum direction facing = NORTH;
    printf("NORTH=%d EAST=%d SOUTH=%d WEST=%d\n", NORTH, EAST, SOUTH, WEST);
    printf("sizeof(facing) = %zu\n", sizeof(facing));

    for (int i = 0; i < 5; i++) {
        printf("Facing %d\n", facing);
        facing = turn_right(facing);
    }
    return 0;
}
```

Output:

    NORTH=0 EAST=1 SOUTH=2 WEST=3
    sizeof(facing) = 4
    Facing 0
    Facing 1
    Facing 2
    Facing 3
    Facing 0

- **`enum direction { NORTH, EAST, SOUTH, WEST };`** mendeklarasikan
  tipe `enum direction`, sama seperti `struct player { ... };`
  mendeklarasikan `struct player` di Bab 31. Nama tipenya terdiri dari
  kedua kata itu.
- **Nama-nama di dalam kurung kurawal adalah enumerator**, disebut juga
  konstanta enumerasi. Mereka konstanta bertipe `int`, jadi ditulis
  dengan HURUF_BESAR seperti konstanta lain di buku ini. Yang pertama
  bernilai 0, dan setiap yang berikutnya satu lebih besar.
- **Variabel enum adalah bilangan bulat.** `sizeof(facing)` di sini 4,
  ukuran sebuah `int`, dan `printf` mencetaknya dengan `%d`. Aritmetika
  berlaku: `(facing + 1) % 4` mengubah WEST (3) kembali menjadi NORTH
  (0).

Yang ditambahkan enum adalah nama-namanya, dan tipe yang menyatakan
untuk apa sebuah variabel. `enum direction facing` memberi tahu pembaca
bahwa `facing` menyimpan arah; `int facing` tidak.

Yang **tidak** ditambahkan enum adalah pemeriksaan. C mengonversi
antara enum dan `int` tanpa berkata apa-apa, jadi `facing = 7;`
di-compile tanpa warning, padahal 7 bukan arah. Variabel enum bisa
menyimpan nilai `int` apa pun; enumerator hanyalah nama untuk sebagian
di antaranya.

::: note
Enumerator adalah nama di tingkat file, seperti nama fungsi. Dua enum
di file yang sama tidak bisa sama-sama punya `NONE`. Itulah sebabnya
program yang lebih besar memberi awalan pada setiap enumerator, seperti
`SHAPE_CIRCLE` dan `SHAPE_RECTANGLE` nanti di bab ini.
:::

## Nilai sendiri

Enumerator bisa diberi nilai dengan `=`. Enumerator tanpa nilai bernilai
satu lebih besar dari enumerator sebelumnya. Ini
`exercises/33/02-explicit-values.c`:

```c
// Chapter 33 example: enumerators with values of their own. An
// enumerator without "= value" is one more than the one before it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o explicit-values exercises/33/02-explicit-values.c
// Run:     ./explicit-values

#include <stdio.h>

enum coin { COIN_100 = 100, COIN_200 = 200, COIN_500 = 500, COIN_1000 = 1000 };

enum month { JANUARY = 1, FEBRUARY, MARCH, APRIL };

int main(void) {
    int total = 2 * COIN_500 + COIN_200 + 3 * COIN_100;
    printf("Total: Rp%d\n", total);
    printf("JANUARY=%d FEBRUARY=%d MARCH=%d APRIL=%d\n",
           JANUARY, FEBRUARY, MARCH, APRIL);
    return 0;
}
```

Output:

    Total: Rp1500
    JANUARY=1 FEBRUARY=2 MARCH=3 APRIL=4

`enum coin` memberi nilai pada setiap enumerator, karena nilai koin
ditentukan oleh koinnya, bukan oleh urutannya. `enum month` hanya
menggeser awalnya: `JANUARY = 1` membuat bulan dihitung dari 1 seperti
kalender, dan sisanya mengikuti.

Beri nilai kalau angkanya punya arti di luar program: koin, bulan, kode
yang diharapkan program lain. Kalau angkanya hanya untuk membedakan
nilai-nilainya, biarkan saja dan biarkan dihitung dari 0. Dengan begitu
enum-nya juga bisa menjadi indeks array, yang dibahas di bawah.

## enum dan switch

`switch` bisa memilih berdasarkan nilai enum, dengan sebuah enumerator
di setiap `case`. Ini `exercises/33/03-switch.c`:

```c
// Chapter 33 example: a switch over an enum, with no default. If a case
// is missing, -Wall makes GCC name the enumerator it does not handle.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o switch exercises/33/03-switch.c
// Run:     ./switch

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST };

// Returns the name of a direction.
const char *direction_name(enum direction d) {
    switch (d) {
    case NORTH:
        return "north";
    case EAST:
        return "east";
    case SOUTH:
        return "south";
    case WEST:
        return "west";
    }
    return "unknown";
}

// Returns the direction that points the other way.
enum direction opposite(enum direction d) {
    switch (d) {
    case NORTH:
        return SOUTH;
    case EAST:
        return WEST;
    case SOUTH:
        return NORTH;
    case WEST:
        return EAST;
    }
    return d;
}

int main(void) {
    enum direction d = EAST;
    printf("%s is the opposite of %s\n",
           direction_name(opposite(d)), direction_name(d));
    printf("A bad value: %s\n", direction_name(7));
    return 0;
}
```

Output:

    west is the opposite of east
    A bad value: unknown

Setiap `case` diakhiri `return`, bukan `break`; `return` keluar dari
`switch` dan dari fungsinya sekaligus, jadi tidak ada yang jatuh ke
`case` berikutnya.

Switch-switch ini **tidak punya `default`**. Bab 16 bilang selalu
tulis `default`; switch atas enum adalah pengecualiannya, dan ini
alasannya. Hapus baris-baris `case WEST:` dari `direction_name` lalu
compile:

    exercises/33/03-switch.c: In function 'direction_name':
    exercises/33/03-switch.c:12:5: warning: enumeration value 'WEST' not handled in switch [-Wswitch]
       12 |     switch (d) {
          |     ^~~~~~

Dengan `-Wall`, GCC mencocokkan switch atas enum dengan daftar enum-nya,
dan menyebut setiap enumerator yang tidak punya `case`. Ini paling
berguna belakangan: saat nilai kelima ditambahkan ke enum, setiap switch
yang belum menanganinya mendapat warning, dan warning-warning itu
menjadi daftar tempat yang harus diubah. `default` mematikan pemeriksaan
ini, karena dengan `default` setiap nilai sudah ditangani, oleh
`default`. Program di-compile tanpa suara dan melakukan apa pun yang
dilakukan `default` untuk nilai baru itu. Soal 2 di PR menunjukkan
bedanya.

`return` sesudah setiap switch tetap diperlukan. Variabel enum bisa
menyimpan `int` apa pun (`direction_name(7)` di-compile tanpa warning),
jadi GCC tidak bisa menganggap salah satu `case` pasti berjalan. Hapus
`return "unknown";` dan GCC mengatakannya:

    exercises/33/03-switch.c: In function 'direction_name':
    exercises/33/03-switch.c:22:1: warning: control reaches end of non-void function [-Wreturn-type]
       22 | }
          | ^

Jadi switch atas enum di buku ini punya `case` untuk setiap enumerator,
tanpa `default`, dan sesudah switch ada `return` (atau statement lain)
untuk nilai yang sama sekali tidak ada di enum.

::: try-this
Tambahkan `NORTH_EAST` di akhir `enum direction` di
`exercises/33/03-switch.c` lalu compile. Berapa warning yang muncul,
dan fungsi mana yang disebut? Tambahkan `case`-nya (kebalikan dari
timur laut adalah barat daya, yang belum ada di enum: tambahkan juga,
lalu compile lagi).
:::

## Penghitung di akhir, dan tabel

Enum yang dihitung dari 0 bisa menjadi indeks array. Satu enumerator
lagi di akhir, sesudah nilai-nilai yang sebenarnya, lalu menjadi jumlah
nilainya. Ini `exercises/33/04-names-table.c`:

```c
// Chapter 33 example: a COUNT enumerator at the end gives the number of
// values. It sizes a table of names indexed by the enum, and a loop can
// go over every value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o names-table exercises/33/04-names-table.c
// Run:     ./names-table

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST, DIRECTION_COUNT };

static const char *const DIRECTION_NAMES[DIRECTION_COUNT] = {
    [NORTH] = "north",
    [EAST] = "east",
    [SOUTH] = "south",
    [WEST] = "west",
};

// How far one step in each direction moves on a map.
static const int STEP_X[DIRECTION_COUNT] = {[EAST] = 1, [WEST] = -1};
static const int STEP_Y[DIRECTION_COUNT] = {[NORTH] = -1, [SOUTH] = 1};

int main(void) {
    for (enum direction d = NORTH; d < DIRECTION_COUNT; d++) {
        printf("%-5s x %2d, y %2d\n", DIRECTION_NAMES[d], STEP_X[d], STEP_Y[d]);
    }

    int x = 0;
    int y = 0;
    enum direction path[5] = {NORTH, NORTH, EAST, SOUTH, EAST};
    for (size_t i = 0; i < 5; i++) {
        x += STEP_X[path[i]];
        y += STEP_Y[path[i]];
    }
    printf("After the path: x %d, y %d\n", x, y);
    return 0;
}
```

Output:

    north x  0, y -1
    east  x  1, y  0
    south x  0, y  1
    west  x -1, y  0
    After the path: x 2, y -1

- **`DIRECTION_COUNT`** bernilai 4, karena ia datang sesudah empat arah.
  Ia bukan arah; ia jumlahnya. Saat sebuah arah ditambahkan sebelumnya,
  jumlahnya naik dengan sendirinya.
- **Enumerator adalah konstanta dalam arti yang dibutuhkan C untuk
  ukuran array.** Bab 25 menunjukkan bahwa `const int` tidak bisa
  menjadi ukuran array di luar fungsi, dan itu salah satu dari dua
  tempat yang membutuhkan `#define`. Enumerator bisa:
  `DIRECTION_NAMES[DIRECTION_COUNT]` di tingkat file berhasil
  di-compile. Begitu juga `size_t counts[DIRECTION_COUNT] = {0};` di
  dalam fungsi.
- **`[NORTH] = "north"`** adalah designated initialiser untuk array:
  Bab 31 menamai member struct di dalam kurung kurawal, dan elemen
  array dinamai dengan indeksnya di dalam kurung siku. Setiap nama
  ditulis di sebelah nilai miliknya, jadi tabelnya tetap benar walaupun
  urutan enum berubah. Elemen yang tidak dinamai bernilai 0, itulah
  sebabnya `STEP_X` hanya menamai `EAST` dan `WEST`.
- **`const char *const`**: tabel ini menyimpan pointer ke teks yang
  tidak boleh diubah (`const char *`), dan pointer-nya sendiri juga
  tidak boleh diubah (`const` yang kedua). `static` membuat tabelnya
  privat untuk file itu, seperti di Bab 25.
- **`for (enum direction d = NORTH; d < DIRECTION_COUNT; d++)`**
  mengunjungi setiap arah. Karena penghitungnya mengikuti nilai
  terakhir, loop-nya tetap benar sesudah arah baru ditambahkan.

Tabel menggantikan switch kalau setiap nilai dipetakan ke data: nama,
langkah, harga. Switch lebih cocok kalau nilai-nilainya butuh kode yang
berbeda.

Penghitung punya satu harga. `DIRECTION_COUNT` adalah enumerator seperti
yang lain, jadi switch atas `enum direction` tanpa
`case DIRECTION_COUNT:` mendapat warning `enumeration value
'DIRECTION_COUNT' not handled in switch`. Cantumkan bersama nilai yang
bukan arah:

```c
    case DIRECTION_COUNT:
        break;
    }
    return "unknown";
```

### Enum sebagai ganti angka dan `#define`

Petualangan Teks memakai `#define` untuk ukuran-ukurannya dan angka
biasa untuk arah dan ruangan:

```c
#define ROOM_COUNT 4
#define DIRECTION_COUNT 6
```

Dengan enum, nama-nama arah dan jumlahnya berasal dari satu daftar, dan
jumlahnya tidak mungkin berbeda dari daftarnya:

```c
enum direction { DIR_NORTH, DIR_SOUTH, DIR_EAST, DIR_WEST, DIR_UP, DIR_DOWN, DIRECTION_COUNT };
```

Fungsi yang menerima `enum direction` menyatakan apa yang diinginkannya.
Fungsi yang menerima `int` bisa berarti ruangan, arah atau barang.
Pakai enum untuk sekumpulan nilai yang saling terkait; simpan `#define`
untuk satu ukuran yang bukan bagian dari kumpulan apa pun, seperti
ukuran buffer di header. `enum { NAME_SIZE = 20 };` di tingkat file,
enum tanpa nama tipe, juga bisa dipakai sebagai satu konstanta, dan
sebagian program memakainya begitu.

::: try-this
Di `exercises/33/04-names-table.c`, ubah urutan enum menjadi
`{ WEST, NORTH, EAST, SOUTH, DIRECTION_COUNT }`, compile dan jalankan.
Apakah output-nya masih benar? Lalu tulis ulang `DIRECTION_NAMES` tanpa
designator `[NORTH] =`, sebagai daftar biasa dengan urutan lama, dan
jalankan lagi.
:::

## typedef

**`typedef`** memberi tipe yang sudah ada sebuah nama kedua. Ia tidak
membuat tipe baru dan tidak mengubah apa pun pada tipe lama; ia hanya
menambahkan nama. Ditulis seperti deklarasi variabel dengan `typedef`
di depannya, dan nama yang tadinya menjadi variabel menjadi nama
tipenya:

```c
typedef unsigned char byte;     // byte is now another name for unsigned char
byte b = 200;
```

Selama ini kamu sudah memakai dua typedef dari library C. Output
preprocessor dari Bab 25 menunjukkannya:

```bash
gcc -std=c17 -E -P exercises/33/01-enum.c | grep -E ' (size_t|FILE);$'
```

Output:

    typedef long unsigned int size_t;
    typedef struct _IO_FILE FILE;

`size_t` adalah `unsigned long` di sistem ini, dan di sistem lain bisa
tipe lain dengan ukuran yang pas. Itulah gunanya typedef: program
menulis `size_t`, dan setiap sistem mengisi tipenya sendiri. `FILE`,
yang dipakai Bab 36 untuk file, adalah struct yang namanya tidak ingin
dijadikan sandaran oleh library-nya.

### typedef untuk struct

Banyak program C memberi struct-nya nama satu kata dengan typedef.
Kamu akan bertemu bentuk-bentuk ini di kode lain:

```c
struct point { int x; int y; };
typedef struct point point;             // point means struct point

typedef struct player {                 // in one declaration
    char name[20];
    int score;
} Player;

typedef struct {                        // a struct with no tag at all
    double width;
    double height;
} Size;
```

Sesudahnya, `point p;`, `Player best;` dan `Size s;` mendeklarasikan
variabel tanpa kata `struct`.

**Buku ini tidak melakukannya.** Buku ini tetap menulis
`struct player`, `enum direction` dan `union number` lengkap, dan
memakai typedef hanya untuk tipe pointer fungsi (di bawah).
Alasannya:

- Kata `struct` memberi tahu pembaca apa sebuah nilai: sesuatu dengan
  member, dibaca dengan `.` atau `->`, disalin utuh oleh `=`,
  dibandingkan member demi member karena `==` tidak berlaku untuknya
  (Bab 31). Nama typedef menyembunyikan itu.
- Itulah yang kamu tulis sejak Bab 31, dan yang ditulis kernel Linux
  serta banyak proyek C lain.
- Typedef menghemat satu kata. Tipe pointer fungsi adalah satu-satunya
  kasus yang benar-benar menghemat usaha membaca.

Kedua gaya itu C yang benar. Di proyek yang sudah memakai salah satunya,
ikuti gaya itu.

::: note
Nama yang berakhiran `_t`, seperti `size_t`, dicadangkan oleh POSIX,
standar di balik Linux dan macOS, untuk tipe-tipenya sendiri. Jangan
pakai akhiran itu untuk typedef milikmu.
:::

### typedef untuk pointer fungsi

Bab 27 mengirim fungsi pembanding ke `qsort` dan menunjukkan tipe
parameternya: `int (*)(const void *, const void *)`, "pointer ke fungsi
yang menerima dua `const void *` dan mengembalikan `int`". glibc memberi
tipe itu nama, `__compar_fn_t`, dan pesan error di Bab 27
menampilkannya. Program bisa melakukan hal yang sama. Ini
`exercises/33/05-typedef.c`:

```c
// Chapter 33 example: typedef gives a type a second name. Here it names
// the type of a qsort compare function, so a table of compare functions
// and a parameter that takes one are easy to read.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o typedef exercises/33/05-typedef.c
// Run:     ./typedef

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*compare_fn)(const void *a, const void *b);

struct player {
    char name[20];
    int score;
};

enum sort_order { BY_NAME, BY_SCORE, SORT_ORDER_COUNT };

int compare_by_name(const void *a, const void *b) {
    const struct player *left = a;
    const struct player *right = b;
    return strcmp(left->name, right->name);
}

// Highest score first.
int compare_by_score(const void *a, const void *b) {
    const struct player *left = a;
    const struct player *right = b;
    if (left->score > right->score) {
        return -1;
    }
    if (left->score < right->score) {
        return 1;
    }
    return 0;
}

static const compare_fn COMPARERS[SORT_ORDER_COUNT] = {
    [BY_NAME] = compare_by_name,
    [BY_SCORE] = compare_by_score,
};

static const char *const ORDER_NAMES[SORT_ORDER_COUNT] = {
    [BY_NAME] = "By name",
    [BY_SCORE] = "By score",
};

void print_players(const struct player *players, size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("  %-6s %3d\n", players[i].name, players[i].score);
    }
}

void sort_players(struct player *players, size_t count, compare_fn compare) {
    qsort(players, count, sizeof *players, compare);
}

int main(void) {
    struct player players[4] = {
        {.name = "Keiko", .score = 82},
        {.name = "Budi", .score = 95},
        {.name = "Ana", .score = 77},
        {.name = "Mei", .score = 88},
    };

    for (enum sort_order order = BY_NAME; order < SORT_ORDER_COUNT; order++) {
        sort_players(players, 4, COMPARERS[order]);
        printf("%s:\n", ORDER_NAMES[order]);
        print_players(players, 4);
    }
    return 0;
}
```

Output:

    By name:
      Ana     77
      Budi    95
      Keiko   82
      Mei     88
    By score:
      Budi    95
      Mei     88
      Keiko   82
      Ana     77

**Membaca typedef-nya.** Tanpa `typedef`,
`int (*compare_fn)(const void *a, const void *b);` akan mendeklarasikan
variabel `compare_fn` yang menunjuk ke fungsi semacam itu. Dengan
`typedef` di depannya, `compare_fn` adalah nama tipe pointer itu.
Kurung di sekitar `*compare_fn` penting: tanpanya,
`int *compare_fn(const void *, const void *)` adalah fungsi yang
mengembalikan `int *`.

**Memakainya.** Sesudah typedef, pointer fungsi terbaca seperti tipe
lain:

- parameter: `compare_fn compare` di `sort_players`, yang bentuk
  lengkapnya `int (*compare)(const void *, const void *)`;
- array: `COMPARERS[SORT_ORDER_COUNT]` menyimpan satu fungsi per urutan.
  Tanpa typedef, deklarasi yang sama menjadi
  `static int (*const COMPARERS[SORT_ORDER_COUNT])(const void *, const void *)`.

**Memanggilnya.** `COMPARERS[order]` adalah pointer fungsi; `qsort`
yang memanggilnya. Program juga bisa memanggilnya langsung, dengan
kurung sesudahnya seperti fungsi biasa:
`COMPARERS[BY_NAME](&players[0], &players[1])`.

Enum dan tabel bersama-sama menggantikan switch atas urutan: menambah
urutan ketiga berarti satu enumerator, satu fungsi, satu baris di
setiap tabel.

## union

**Union** dideklarasikan seperti struct, tapi member-nya tidak
berurutan di memori: semuanya mulai di alamat yang sama, dan berbagi
memori itu. Menulis satu member menimpa yang lain. Ini
`exercises/33/06-union.c`:

```c
// Chapter 33 example: the members of a union share the same memory. A
// union is as large as its largest member, and only the member written
// last holds a meaningful value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o union exercises/33/06-union.c
// Run:     ./union

#include <stdio.h>

union number {
    int whole;
    double real;
};

struct both {
    int whole;
    double real;
};

int main(void) {
    printf("sizeof(union number) = %zu\n", sizeof(union number));
    printf("sizeof(struct both)  = %zu\n", sizeof(struct both));

    union number n;
    n.whole = 42;
    printf("whole = %d\n", n.whole);

    n.real = 3.14;                      // overwrites the bytes of whole
    printf("real  = %.2f\n", n.real);
    printf("whole = %d (meaningless: these are bytes of 3.14)\n", n.whole);

    printf("&n.whole = %p\n", (void *) &n.whole);
    printf("&n.real  = %p\n", (void *) &n.real);
    return 0;
}
```

Output (alamatnya berbeda setiap kali jalan):

    sizeof(union number) = 8
    sizeof(struct both)  = 16
    whole = 42
    real  = 3.14
    whole = 1374389535 (meaningless: these are bytes of 3.14)
    &n.whole = 0x7ffddf269b50
    &n.real  = 0x7ffddf269b50

- **Ukuran.** Union sebesar member terbesarnya: 8 byte, sebuah
  `double`. Struct dengan member yang sama butuh tempat untuk keduanya,
  4 + 8, ditambah 4 byte padding (Bab 31): 16.
- **Memori bersama.** Kedua member punya alamat yang sama. Sesudah
  `n.real = 3.14;`, 4 byte pertama dari 8 byte 3.14 itulah yang dibaca
  `n.whole`, dan sebagai `int` nilainya 1374389535.
- **Satu member dalam satu waktu.** Union menyimpan satu nilai. Hanya
  member yang terakhir ditulis yang bermakna.

Union menghemat memori kalau sebuah nilai berupa salah satu dari
beberapa jenis, tapi tidak pernah dua sekaligus. Sendirian, union tidak
ingat member mana yang terakhir ditulis. Itu tugas bagian berikutnya.

## Tagged union

**Tagged union** adalah struct dengan dua bagian: sebuah enum, **tag**,
yang menyatakan jenis nilai yang disimpannya, dan sebuah union dengan
satu member per jenis. Setiap potong kode memeriksa tag sebelum membaca
union-nya. Ini `exercises/33/07-tagged-union.c`:

```c
// Chapter 33 example: a tagged union. The enum member kind says which
// member of the union holds the value, and every function checks kind
// before it reads the union.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o tagged-union exercises/33/07-tagged-union.c
// Run:     ./tagged-union

#include <stdio.h>

enum shape_kind { SHAPE_CIRCLE, SHAPE_RECTANGLE };

struct circle {
    double radius;
};

struct rectangle {
    double width;
    double height;
};

struct shape {
    enum shape_kind kind;
    union {
        struct circle circle;
        struct rectangle rectangle;
    };
};

const double PI = 3.14159265358979;

double shape_area(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return PI * s->circle.radius * s->circle.radius;
    case SHAPE_RECTANGLE:
        return s->rectangle.width * s->rectangle.height;
    }
    return 0.0;
}

void print_shape(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        printf("circle, radius %.1f", s->circle.radius);
        break;
    case SHAPE_RECTANGLE:
        printf("rectangle, %.1f x %.1f", s->rectangle.width, s->rectangle.height);
        break;
    }
    printf(": area %.2f\n", shape_area(s));
}

int main(void) {
    struct shape shapes[3] = {
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}},
        {.kind = SHAPE_RECTANGLE, .rectangle = {.width = 3.0, .height = 2.0}},
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 2.5}},
    };

    printf("sizeof(struct shape) = %zu\n", sizeof(struct shape));
    for (size_t i = 0; i < 3; i++) {
        print_shape(&shapes[i]);
    }
    return 0;
}
```

Output:

    sizeof(struct shape) = 24
    circle, radius 1.0: area 3.14
    rectangle, 3.0 x 2.0: area 6.00
    circle, radius 2.5: area 19.63

- **Union-nya tidak bernama.** Ia member dari `struct shape` tanpa tag
  tipe dan tanpa nama member, sebuah **anonymous union** (C11 ke atas).
  Member-nya dicapai seolah-olah member struct itu sendiri:
  `s->circle.radius`, bukan `s->something.circle.radius`.
- **Setiap jenis adalah struct sendiri.** `struct circle` dan
  `struct rectangle` menyimpan apa yang dibutuhkan jenis itu. Union-nya
  sebesar yang lebih besar, 16 byte; dengan tag 4 byte dan padding,
  sebuah shape berukuran 24.
- **Inisialisasi.** `.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}`
  mengisi tag dan member yang cocok. Keduanya selalu berpasangan.
- **Setiap pembaca melakukan switch atas `kind`,** tanpa `default`,
  supaya jenis shape baru membuat GCC menunjuk setiap fungsi yang harus
  mempelajarinya (Soal 4 di PR).

Array `struct shape` menyimpan lingkaran dan persegi panjang
berdampingan, yang tidak bisa dilakukan array `struct circle`. Untuk
itulah tagged union: satu tipe untuk "salah satu dari jenis-jenis ini",
seperti nilai di kalkulator yang berupa angka atau kata, atau pesan yang
berupa gerakan atau serangan.

## Membaca member yang salah

Tidak ada apa pun di C yang menghubungkan tag dengan union-nya. Kalau
tag bilang lingkaran dan yang ditulis adalah member persegi panjang,
program membaca byte-byte lebar sebagai jari-jari. Ini
`exercises/33/08-wrong-member.c`, yang sengaja berisi bug; tipe-tipenya
dan `shape_area` sama seperti di contoh sebelumnya:

```c
struct shape make_square(double side) {
    struct shape s = {
        .kind = SHAPE_CIRCLE,           // BUG: should be SHAPE_RECTANGLE
        .rectangle = {.width = side, .height = side},
    };
    return s;
}

int main(void) {
    struct shape square = make_square(2.0);
    printf("Area of a 2 x 2 square: %.2f\n", shape_area(&square));
    return 0;
}
```

Output:

    Area of a 2 x 2 square: 12.57

Jawaban yang benar 4.00. `shape_area` melihat `SHAPE_CIRCLE`, membaca
`circle.radius`, yang merupakan 8 byte yang sama dengan
`rectangle.width`, dan menghitung luas lingkaran berjari-jari 2.

Tidak ada warning dengan `-Wall -Wextra`, dan AddressSanitizer (Bab 30)
juga tidak punya apa-apa untuk dilaporkan: setiap byte yang dibaca
milik `square`, dan setiap byte sudah ditulis sebelumnya. Memorinya
baik-baik saja; hanya maknanya yang salah. Tidak ada alat di buku ini
yang menemukan bug ini. Pertahanannya adalah kebiasaan:

- **Isi tag dan member-nya bersamaan**, dalam satu initialiser atau
  dalam satu fungsi kecil per jenis, seperti `make_square`. Dengan
  begitu hanya ada satu tempat untuk diperiksa.
- **Baca union hanya di dalam switch atas tag**, di `case` untuk member
  itu.
- **Jaga agar tempat yang menyentuh union tetap sedikit.** Sisa program
  memanggil `shape_area` dan `print_shape` dan tidak pernah melihat
  union-nya.

::: try-this
Perbaiki `exercises/33/08-wrong-member.c`. Lalu balik bug-nya: biarkan
`.kind = SHAPE_RECTANGLE`, tapi inisialisasi `.circle = {.radius = side}`
alih-alih persegi panjangnya. Apa yang dicetak program sekarang? Member
mana yang dibaca `shape_area` padahal tidak pernah ditulis?
:::

## PR

File PR ada di `exercises/33/homework/`. Setiap starter bisa di-compile
tanpa warning dan dijalankan. Solusinya menulis `struct` dan `enum`
lengkap, dan memakai typedef hanya untuk tipe pointer fungsi, seperti
bab ini.

::: homework
### Soal 1 — Lampu lalu lintas

Buka `exercises/33/homework/01-traffic-light.c`. Dengan
`enum light { RED, GREEN, YELLOW }`, tulis `next_light`, `light_name`
dan `light_seconds`, masing-masing berupa switch dengan `case` untuk
setiap lampu dan tanpa `default`. Mulai dari merah, cetak lima langkah
dan totalnya:

    red    for 30 seconds
    green  for 25 seconds
    yellow for 5 seconds
    red    for 30 seconds
    green  for 25 seconds
    Total: 115 seconds

### Soal 2 — Tiket yang hilang

Buka `exercises/33/homework/02-ticket-prices.c`. `STUDENT` ditambahkan
ke enum belakangan, dan program mencetak `unknown  Rp0` untuknya, tanpa
warning apa pun. Hapus kedua label `default`, compile, baca
warning-nya, dan perbaiki programnya:

    adult    Rp25000
    child    Rp15000
    student  Rp18000
    adult    Rp25000
    senior   Rp20000
    student  Rp18000
    Total:   Rp121000

### Soal 3 — Nama, bukan angka

Buka `exercises/33/homework/03-task-status.c`. Status sebuah tugas
adalah 0, 1 atau 2. Tulis ulang dengan `enum status { TODO, DOING,
DONE, STATUS_COUNT }`, tabel nama yang diindeks dengan status, dan
array hitungan yang diindeks dengan status, sehingga tidak ada
if-chain yang tersisa. Output-nya tetap sama:

    Write outline    done
    Draft chapter 1  doing
    Draw diagrams    to do
    Check examples   done
    Send to editor   to do
    to do: 2
    doing: 1
    done: 2

### Soal 4 — Tambahkan segitiga

Buka `exercises/33/homework/04-triangle.c`. Tambahkan jenis shape
ketiga, segitiga dengan alas dan tinggi (luas: alas kali tinggi dibagi
2). Tambahkan `SHAPE_TRIANGLE` ke enum lebih dulu, dan biarkan
warning-warning memberi tahu apa lagi yang harus diubah. Shape ketiga
di `main` menjadi segitiga dengan alas 4.0 dan tinggi 3.0:

    circle, radius 1.0: area 3.14
    rectangle, 3.0 x 2.0: area 6.00
    triangle, base 4.0, height 3.0: area 6.00
    Total area: 15.14

### Tantangan — Kalkulator dengan tabel

Buka `exercises/33/homework/05-calculator.c`. Baca baris seperti
`7 * 6` dan cetak hasilnya. Operasinya berupa enum dengan penghitung,
satu fungsi per operasi, dan dua tabel yang diindeks dengan enum:
simbol-simbolnya, dan fungsi-fungsinya sebagai
`typedef int (*operation_fn)(int a, int b);`. `main` tidak boleh berisi
switch atau if-chain atas simbol:

```bash
printf '7 * 6\n10 / 4\n5 ^ 2\n8 / 0\nhello\n3 - 9\n' | ./calculator
```

Output:

    7 * 6 = 42
    10 / 4 = 2
    Unknown operator '^'.
    Cannot divide by zero.
    Write: number operator number
    3 - 9 = -6
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](33-enum-typedef-union-solutions.html).
