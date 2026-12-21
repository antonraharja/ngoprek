# 33. enum, typedef dan union — Solusi PR

File solusi `.c` ada di `exercises/33/homework/solutions/`.

## Soal 1 — Lampu lalu lintas

**Soal.** Tiga fungsi atas `enum light`, masing-masing berupa switch
dengan `case` untuk setiap lampu, dan loop yang mencetak lima langkah
serta totalnya.

**Cara berpikir.** Setiap pertanyaan tentang lampu punya satu jawaban
per lampu: apa berikutnya, apa namanya, berapa lama menyalanya. Itu
berarti satu switch per pertanyaan, dengan tiga `case`. Tidak ada
`case` yang butuh `break`, karena masing-masing melakukan `return`.
Sesudah setiap switch ada `return` untuk nilai yang bukan lampu;
tanpanya, GCC memberi warning `control reaches end of non-void
function`.

Loop-nya menyimpan lampu saat ini di variabel `enum light`, mencetak,
menjumlahkan detiknya, lalu lanjut dengan
`current = next_light(current);`.

**Solusi yang dikerjakan.**

```c
// Homework 33, problem 1 -- solution.
//
// Each function is one switch over the enum, with a case for every light
// and no default. The return after the switch is only reached with a
// value that is not a light. If a fourth light is added to the enum,
// GCC names every switch that needs a new case.

#include <stdio.h>

enum light { RED, GREEN, YELLOW };

enum light next_light(enum light current) {
    switch (current) {
    case RED:
        return GREEN;
    case GREEN:
        return YELLOW;
    case YELLOW:
        return RED;
    }
    return RED;
}

const char *light_name(enum light current) {
    switch (current) {
    case RED:
        return "red";
    case GREEN:
        return "green";
    case YELLOW:
        return "yellow";
    }
    return "unknown";
}

int light_seconds(enum light current) {
    switch (current) {
    case RED:
        return 30;
    case GREEN:
        return 25;
    case YELLOW:
        return 5;
    }
    return 0;
}

int main(void) {
    enum light current = RED;
    int total = 0;

    for (int i = 0; i < 5; i++) {
        printf("%-6s for %d seconds\n", light_name(current), light_seconds(current));
        total += light_seconds(current);
        current = next_light(current);
    }
    printf("Total: %d seconds\n", total);
    return 0;
}
```

    red    for 30 seconds
    green  for 25 seconds
    yellow for 5 seconds
    red    for 30 seconds
    green  for 25 seconds
    Total: 115 seconds

**Kesalahan umum.**

- `return (current + 1) % 3;` di `next_light`. Ini berjalan untuk
  urutan ini, tapi bergantung pada urutan enum, dan orang berikutnya
  yang menambahkan `FLASHING` di akhir mendapat bug yang diam. Switch
  menyatakan lampu mana yang mengikuti lampu mana.
- Menambahkan `default:` "supaya aman". Itu mematikan warning yang akan
  menemukan `case` yang hilang saat lampu baru ditambahkan.

## Soal 2 — Tiket yang hilang

**Soal.** Hapus label `default`, baca warning-nya, dan tambahkan tiket
yang hilang.

**Cara berpikir.** Tanpa `default`, compiler memberi empat warning:

    exercises/33/homework/02-ticket-prices.c: In function 'ticket_name':
    exercises/33/homework/02-ticket-prices.c:24:5: warning: enumeration value 'STUDENT' not handled in switch [-Wswitch]
       24 |     switch (t) {
          |     ^~~~~~
    exercises/33/homework/02-ticket-prices.c: In function 'ticket_price':
    exercises/33/homework/02-ticket-prices.c:35:5: warning: enumeration value 'STUDENT' not handled in switch [-Wswitch]
       35 |     switch (t) {
          |     ^~~~~~
    exercises/33/homework/02-ticket-prices.c: In function 'ticket_name':
    exercises/33/homework/02-ticket-prices.c:32:1: warning: control reaches end of non-void function [-Wreturn-type]
       32 | }
          | ^
    exercises/33/homework/02-ticket-prices.c: In function 'ticket_price':
    exercises/33/homework/02-ticket-prices.c:43:1: warning: control reaches end of non-void function [-Wreturn-type]
       43 | }
          | ^

Dua yang pertama menyebut nilainya dan fungsinya: `STUDENT` hilang di
`ticket_name` dan di `ticket_price`. Dua lainnya bilang setiap fungsi
bisa mencapai akhirnya tanpa `return`, karena variabel enum bisa
menyimpan nilai yang tidak punya `case`. Jadi setiap fungsi mendapat
`case STUDENT:` dan `return` sesudah switch. Bug-nya sudah ada sejak
awal; `default` menyembunyikannya dan mengubahnya menjadi
`unknown  Rp0`.

**Solusi yang dikerjakan.**

```c
// Homework 33, problem 2 -- solution.
//
// With the two default labels gone, GCC printed one warning per switch:
// enumeration value 'STUDENT' not handled in switch. Adding the STUDENT
// case to both fixes the output and the warnings. The returns after the
// switches stay: they are reached only by a value that is not a ticket.

#include <stdio.h>

enum ticket { CHILD, ADULT, SENIOR, STUDENT };

const char *ticket_name(enum ticket t) {
    switch (t) {
    case CHILD:
        return "child";
    case ADULT:
        return "adult";
    case SENIOR:
        return "senior";
    case STUDENT:
        return "student";
    }
    return "unknown";
}

int ticket_price(enum ticket t) {
    switch (t) {
    case CHILD:
        return 15000;
    case ADULT:
        return 25000;
    case SENIOR:
        return 20000;
    case STUDENT:
        return 18000;
    }
    return 0;
}

int main(void) {
    enum ticket sold[6] = {ADULT, CHILD, STUDENT, ADULT, SENIOR, STUDENT};
    int total = 0;

    for (size_t i = 0; i < 6; i++) {
        printf("%-8s Rp%d\n", ticket_name(sold[i]), ticket_price(sold[i]));
        total += ticket_price(sold[i]);
    }
    printf("Total:   Rp%d\n", total);
    return 0;
}
```

    adult    Rp25000
    child    Rp15000
    student  Rp18000
    adult    Rp25000
    senior   Rp20000
    student  Rp18000
    Total:   Rp121000

**Kesalahan umum.**

- Hanya memperbaiki warning yang muncul pertama. Kedua fungsi butuh
  `case`-nya; warning kedua sama nyatanya dengan yang pertama.
- Mengembalikan `default` untuk membungkam warning `-Wreturn-type`.
  `return` sesudah switch melakukan hal yang sama dan tetap membuat
  `-Wswitch` bekerja.

## Soal 3 — Nama, bukan angka

**Soal.** Ganti angka 0, 1 dan 2 dengan enum, tabel nama dan array
hitungan.

**Cara berpikir.** Tiga hal di starter bergantung pada arti angkanya:
komentar pada `status`, if-chain yang mencetak nama, dan tiga
penghitungnya. Enum yang dihitung dari 0 dengan `STATUS_COUNT` di akhir
menggantikan ketiganya:

- Member-nya menjadi `enum status status;`, dan initialiser-nya
  menulis `DONE`, bukan `2`.
- `STATUS_NAMES[tasks[i].status]` adalah namanya; tanpa if-chain.
- `counts[tasks[i].status]++` menghitung; `size_t counts[STATUS_COUNT]
  = {0};` bisa karena `STATUS_COUNT` adalah konstanta.
- Satu loop atas semua status mencetak hitungannya.

**Solusi yang dikerjakan.**

```c
// Homework 33, problem 3 -- solution.
//
// The numbers 0, 1 and 2 become TODO, DOING and DONE. STATUS_COUNT,
// the last enumerator, sizes both the table of names and the array of
// counts, and the counting loop uses a status as an index, so the
// if-chains are gone. A fourth status needs one enumerator and one name.

#include <stdio.h>

enum status { TODO, DOING, DONE, STATUS_COUNT };

static const char *const STATUS_NAMES[STATUS_COUNT] = {
    [TODO] = "to do",
    [DOING] = "doing",
    [DONE] = "done",
};

struct task {
    char title[30];
    enum status status;
};

int main(void) {
    struct task tasks[5] = {
        {.title = "Write outline", .status = DONE},
        {.title = "Draft chapter 1", .status = DOING},
        {.title = "Draw diagrams", .status = TODO},
        {.title = "Check examples", .status = DONE},
        {.title = "Send to editor", .status = TODO},
    };
    size_t counts[STATUS_COUNT] = {0};

    for (size_t i = 0; i < 5; i++) {
        printf("%-16s %s\n", tasks[i].title, STATUS_NAMES[tasks[i].status]);
        counts[tasks[i].status]++;
    }

    for (enum status s = TODO; s < STATUS_COUNT; s++) {
        printf("%s: %zu\n", STATUS_NAMES[s], counts[s]);
    }
    return 0;
}
```

Output-nya sama seperti sebelum perubahan.

**Kesalahan umum.**

- `counts[tasks[i].status]++;` dengan `counts` yang tidak diisi `{0}`.
  Array lokal mulai dengan apa pun yang ada di memori itu (Bab 30).
- Menulis tabel nama tanpa designator, sebagai daftar biasa. Itu
  berjalan sampai seseorang mengubah urutan enum.
- Mengindeks `STATUS_NAMES` dengan `STATUS_COUNT`. Itu satu lewat dari
  ujung, seperti `values[count]`.

## Soal 4 — Tambahkan segitiga

**Soal.** Jenis shape ketiga, ditemukan dengan bantuan warning.

**Cara berpikir.** Ubah enum-nya dulu lalu compile, sebelum menulis
yang lain:

    exercises/33/homework/04-triangle.c: In function 'shape_area':
    exercises/33/homework/04-triangle.c:40:5: warning: enumeration value 'SHAPE_TRIANGLE' not handled in switch [-Wswitch]
       40 |     switch (s->kind) {
          |     ^~~~~~
    exercises/33/homework/04-triangle.c: In function 'print_shape':
    exercises/33/homework/04-triangle.c:50:5: warning: enumeration value 'SHAPE_TRIANGLE' not handled in switch [-Wswitch]
       50 |     switch (s->kind) {
          |     ^~~~~~

Itulah daftar pekerjaannya: `shape_area` dan `print_shape`. Di program
dengan dua puluh fungsi yang melakukan switch atas jenisnya, daftarnya
sama lengkapnya. Lalu datanya: `struct triangle` dengan `base` dan
`height`, dan member `struct triangle triangle;` di union-nya. Setiap
`case` hanya membaca `s->triangle`.

**Solusi yang dikerjakan.**

```c
// Homework 33, problem 4 -- solution.
//
// Adding SHAPE_TRIANGLE to the enum first, before anything else, made
// GCC print "enumeration value 'SHAPE_TRIANGLE' not handled in switch"
// for shape_area and for print_shape: a list of every place to change.
// Then struct triangle, the union member, the two cases and the new
// shape in main.

#include <stdio.h>

enum shape_kind { SHAPE_CIRCLE, SHAPE_RECTANGLE, SHAPE_TRIANGLE };

struct circle {
    double radius;
};

struct rectangle {
    double width;
    double height;
};

struct triangle {
    double base;
    double height;
};

struct shape {
    enum shape_kind kind;
    union {
        struct circle circle;
        struct rectangle rectangle;
        struct triangle triangle;
    };
};

const double PI = 3.14159265358979;

double shape_area(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return PI * s->circle.radius * s->circle.radius;
    case SHAPE_RECTANGLE:
        return s->rectangle.width * s->rectangle.height;
    case SHAPE_TRIANGLE:
        return s->triangle.base * s->triangle.height / 2;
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
    case SHAPE_TRIANGLE:
        printf("triangle, base %.1f, height %.1f", s->triangle.base, s->triangle.height);
        break;
    }
    printf(": area %.2f\n", shape_area(s));
}

int main(void) {
    struct shape shapes[3] = {
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}},
        {.kind = SHAPE_RECTANGLE, .rectangle = {.width = 3.0, .height = 2.0}},
        {.kind = SHAPE_TRIANGLE, .triangle = {.base = 4.0, .height = 3.0}},
    };

    double total = 0.0;
    for (size_t i = 0; i < 3; i++) {
        print_shape(&shapes[i]);
        total += shape_area(&shapes[i]);
    }
    printf("Total area: %.2f\n", total);
    return 0;
}
```

    circle, radius 1.0: area 3.14
    rectangle, 3.0 x 2.0: area 6.00
    triangle, base 4.0, height 3.0: area 6.00
    Total area: 15.14

**Kesalahan umum.**

- Menulis `.kind = SHAPE_TRIANGLE, .rectangle = {...}` karena persegi
  panjang juga punya lebar dan tinggi. Itu di-compile dan mencetak
  sesuatu; itu bug member yang salah dari bab ini.
- `s->triangle.base * s->triangle.height / 2` tidak masalah di sini
  karena nilainya `double`. Dengan member `int`, `/ 2` akan membuang
  setengahnya (Bab 12).

## Tantangan — Kalkulator dengan tabel

**Soal.** Kalkulator yang operasinya ada di dua tabel yang diindeks
dengan enum, dengan typedef untuk tipe pointer fungsinya.

**Cara berpikir.** Bagi pekerjaannya menjadi tiga:

1. **Data.** `enum operation` dengan `OPERATION_COUNT`, tabel simbol
   (`char`) dan tabel fungsi (`operation_fn`), keduanya dengan
   designator, sehingga setiap simbol berada di sebelah operasinya.
2. **Pencarian.** `find_operation` mencari di tabel simbol dengan loop
   atas enum, dan mengembalikan hasilnya lewat pointer, dengan
   mengembalikan `false` kalau tidak ada simbol yang cocok (pola dari
   Bab 26).
3. **Pemakaian.** `main` membaca baris dengan
   `sscanf(line, "%d %c %d", ...)`, mencari simbolnya, dan memanggil
   `OPERATIONS[op](a, b)`: elemennya adalah pointer fungsi, dan
   kurungnya memanggilnya.

Pembagian dengan nol adalah satu-satunya aturan milik satu operasi,
jadi itulah satu-satunya tempat `main` menyebut sebuah operasi:
`op == OP_DIVIDE && b == 0`. Pemeriksaannya datang sebelum pemanggilan,
karena pembagian bilangan bulat dengan nol menghentikan program
(Bab 16).

**Solusi yang dikerjakan.**

```c
// Homework 33, challenge -- solution.
//
// The operations are an enum, and two tables indexed by it hold the
// symbol and the function of each one. find_operation turns a symbol
// into an enum value by searching the symbol table; main then calls the
// function from the other table through an operation_fn. Division is
// the only operation that needs a check before the call, so it is the
// only place that names OP_DIVIDE.

#include <stdbool.h>
#include <stdio.h>

typedef int (*operation_fn)(int a, int b);

enum operation { OP_ADD, OP_SUBTRACT, OP_MULTIPLY, OP_DIVIDE, OPERATION_COUNT };

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    return a / b;
}

static const char OPERATION_SYMBOLS[OPERATION_COUNT] = {
    [OP_ADD] = '+',
    [OP_SUBTRACT] = '-',
    [OP_MULTIPLY] = '*',
    [OP_DIVIDE] = '/',
};

static const operation_fn OPERATIONS[OPERATION_COUNT] = {
    [OP_ADD] = add,
    [OP_SUBTRACT] = subtract,
    [OP_MULTIPLY] = multiply,
    [OP_DIVIDE] = divide,
};

// Finds the operation for symbol. Returns false if there is none.
bool find_operation(char symbol, enum operation *op) {
    for (enum operation o = OP_ADD; o < OPERATION_COUNT; o++) {
        if (OPERATION_SYMBOLS[o] == symbol) {
            *op = o;
            return true;
        }
    }
    return false;
}

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    char symbol = ' ';
    enum operation op = OP_ADD;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d %c %d", &a, &symbol, &b) != 3) {
            puts("Write: number operator number");
            continue;
        }
        if (!find_operation(symbol, &op)) {
            printf("Unknown operator '%c'.\n", symbol);
            continue;
        }
        if (op == OP_DIVIDE && b == 0) {
            puts("Cannot divide by zero.");
            continue;
        }
        printf("%d %c %d = %d\n", a, symbol, b, OPERATIONS[op](a, b));
    }
    return 0;
}
```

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

Menambahkan `%` untuk sisa bagi butuh satu enumerator, satu fungsi dan
satu baris di setiap tabel. Tidak ada yang berubah di `main`.

**Kesalahan umum.**

- `typedef int *operation_fn(int a, int b);` tanpa kurung di sekitar
  `*operation_fn`. Itu tipe fungsi yang mengembalikan `int *`, dan
  tabel berisi tipe itu tidak bisa di-compile.
- `"%d%c %d"` tanpa spasi sebelum `%c`. Berbeda dengan `%d`, `%c` tidak
  melewati spasi, jadi ia membaca spasi sesudah `7`, dan `7 * 6`
  ditolak dengan `Write: number operator number`. Hanya `7*6` yang
  berhasil. Spasi di `"%d %c %d"` melewati spasi apa pun lebih dulu.
- Memanggil fungsinya sebelum pemeriksaan pembagian: `10 / 0`
  menghentikan program dengan `Floating point exception`.

## Selesai?

Sekarang kamu bisa menamai sekumpulan nilai dengan `enum`, membiarkan
GCC menemukan `case` yang hilang, mengindeks tabel dengan enum, memberi
nama tipe pointer fungsi dengan `typedef`, dan menyimpan salah satu dari
beberapa jenis nilai di tagged union. Bab berikutnya,
[Linked list](34-linked-lists.html), membangun daftar dari struct di
heap yang saling menunjuk.
