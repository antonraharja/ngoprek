# 31. Struct — Solusi PR

File solusi `.c` ada di `exercises/31/homework/solutions/`.

## Soal 1 — Persegi panjang

**Soal.** Tulis fungsi-fungsi yang menerima `struct rectangle` by value,
termasuk satu yang mengembalikan salinan yang sudah diubah.

**Cara berpikir.** Setiap fungsi di sini hanya butuh dua angka, dan
struct-nya 8 byte, jadi mengirimnya by value adalah pilihan yang
sederhana. `scaled` memakai pola `level_up`: parameternya salinan, jadi
fungsinya boleh mengubah lalu mengembalikannya, dan persegi panjang
milik pemanggil tetap. `same_size` adalah `same_player` dengan dua
member `int`.

**Solusi yang dikerjakan.**

```c
// Homework 31, problem 1 -- solution.
//
// Each function takes the rectangle by value: it only reads the two
// members. scaled changes its own copy and returns it, so the caller's
// rectangle stays as it was. same_size compares member by member,
// because == does not work on structs.

#include <stdbool.h>
#include <stdio.h>

struct rectangle {
    int width;
    int height;
};

int area(struct rectangle r) {
    return r.width * r.height;
}

int perimeter(struct rectangle r) {
    return 2 * (r.width + r.height);
}

// Returns r with both sides multiplied by factor.
struct rectangle scaled(struct rectangle r, int factor) {
    r.width *= factor;
    r.height *= factor;
    return r;
}

bool same_size(struct rectangle a, struct rectangle b) {
    return a.width == b.width && a.height == b.height;
}

void print_rectangle(struct rectangle r) {
    printf("%d x %d: area %d, perimeter %d\n", r.width, r.height, area(r), perimeter(r));
}

int main(void) {
    struct rectangle small = {.width = 3, .height = 4};
    struct rectangle big = scaled(small, 2);
    struct rectangle other = {.width = 6, .height = 8};

    print_rectangle(small);
    print_rectangle(big);

    bool small_big = same_size(small, big);
    bool big_other = same_size(big, other);
    printf("small and big same size: %d\n", small_big);
    printf("big and other same size: %d\n", big_other);
    return 0;
}
```

    3 x 4: area 12, perimeter 14
    6 x 8: area 48, perimeter 28
    small and big same size: 0
    big and other same size: 1

`print_rectangle` memanggil `area` dan `perimeter` alih-alih menghitung
ulang, jadi setiap rumus ditulis sekali. `small` tetap 3 kali 4 sesudah
`scaled(small, 2)`: hanya salinannya yang dilipatgandakan.

**Kesalahan umum.**

- `void scaled(struct rectangle r, int factor)` yang mengubah `r` dan
  tidak mengembalikan apa-apa. Perubahannya hilang bersama salinannya,
  seperti di `heal_copy`.
- `return a == b;` di `same_size`. Compiler berhenti dengan
  `invalid operands to binary ==`.
- Lupa `;` sesudah definisi struct. Error-nya menunjuk ke baris
  sesudahnya.

## Soal 2 — Nilai kelas

**Soal.** Simpan empat siswa, masing-masing dengan nama dan tiga nilai,
dalam satu array, lalu temukan rata-rata terbaik.

**Cara berpikir.** Satu `struct student` menampung apa yang di Bab 23
butuh dua array: nama dan satu baris nilai. Array siswa itulah
tabelnya. Rata-rata satu siswa hanya butuh siswa itu, jadi
`student_average` menerima satu `struct student`. Mencari yang terbaik
adalah pencarian indeks dari Bab 23, dengan membandingkan rata-rata.

**Solusi yang dikerjakan.**

```c
// Homework 31, problem 2 -- solution.
//
// One array of struct student replaces a names array and a 2D scores
// array. student_average gets one whole student by value and reads its
// scores array. The best student is found by index, as in Chapter 23,
// comparing the averages.

#include <stdio.h>

struct student {
    char name[20];
    int scores[3];
};

double student_average(struct student s) {
    int total = 0;
    for (size_t i = 0; i < 3; i++) {
        total += s.scores[i];
    }
    return total / 3.0;
}

int main(void) {
    struct student class[4] = {
        {"Ana", {78, 85, 91}},
        {"Budi", {64, 70, 58}},
        {"Keiko", {88, 92, 95}},
        {"Mei", {90, 72, 81}},
    };
    size_t count = sizeof(class) / sizeof(class[0]);

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        double average = student_average(class[i]);
        printf("%-6s %3d %3d %3d  average %.1f\n", class[i].name, class[i].scores[0],
               class[i].scores[1], class[i].scores[2], average);
        if (average > student_average(class[best])) {
            best = i;
        }
    }
    printf("Best: %s\n", class[best].name);
    return 0;
}
```

    Ana     78  85  91  average 84.7
    Budi    64  70  58  average 64.0
    Keiko   88  92  95  average 91.7
    Mei     90  72  81  average 81.0
    Best: Keiko

`total / 3.0` membagi dengan `double`, jadi rata-ratanya tetap punya
pecahan (Bab 12). Initializer-nya punya satu pasang kurung kurawal per
siswa dan pasangan kedua di dalamnya untuk array nilai:
`{"Ana", {78, 85, 91}}`.

Loop-nya memanggil `student_average(class[best])` lagi di setiap
putaran. Itu sedikit kerja tambahan demi kode yang lebih jelas;
menyimpan rata-rata terbaik di variabel juga bisa.

**Kesalahan umum.**

- `{"Ana", 78, 85, 91}` tanpa kurung kurawal dalam. GCC menerimanya,
  karena nilainya mengisi member menurut urutan, tapi `-Wall` memberi
  warning `missing braces around initializer`.
- Pembagian bilangan bulat: `total / 3` menghasilkan 84, bukan 84.7.
- Memulai `best` dari rata-rata 0 alih-alih dari indeks 0. Itu berhasil
  di sini, tapi gagal untuk daftar yang semua rata-ratanya bisa
  negatif; memulai dari elemen pertama selalu berhasil.

## Soal 3 — Perbaiki error struct

**Soal.** Temukan dan perbaiki empat kesalahan dengan struct.

**Cara berpikir.** Compile, perbaiki error pertama, compile lagi.
Putaran pertama:

    exercises/31/homework/03-fix-structs.c:21:1: error: expected ';', identifier or '(' before 'void'
       21 | void print_item(struct item it) {
          | ^~~~
    exercises/31/homework/03-fix-structs.c: In function 'main':
    exercises/31/homework/03-fix-structs.c:27:5: error: unknown type name 'item'; use 'struct' keyword to refer to the type
       27 |     item rope = lamp;
          |     ^~~~
          |     struct 

diikuti lima error lagi yang semuanya datang dari `rope` yang bukan
struct. Baris 21 adalah baris sesudah definisi struct: `;`-nya hilang.
Sesudah menambahkannya dan `struct` sebelum `item`, putaran kedua
menunjukkan dua sisanya:

    exercises/31/homework/03-fix-structs.c: In function 'main':
    exercises/31/homework/03-fix-structs.c:28:15: error: assignment to expression with array type
       28 |     rope.name = "Rope";
          |               ^
    exercises/31/homework/03-fix-structs.c:33:14: error: invalid operands to binary == (have 'struct item' and 'struct item')
       33 |     if (lamp == rope) {
          |              ^~

**Solusi yang dikerjakan.**

```c
// Homework 31, problem 3 -- solution.
//
// 1. A struct definition ends with a semicolon after the closing brace.
// 2. The type is struct item, with the keyword, not item.
// 3. An array member cannot be assigned; the name is copied with
//    snprintf into rope.name.
// 4. Structs have no ==. Two items are the same when every member is
//    equal, compared one at a time in same_item.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct item {
    char name[20];
    int quantity;
};

void print_item(struct item it) {
    printf("%s: %d in stock\n", it.name, it.quantity);
}

bool same_item(struct item a, struct item b) {
    return strcmp(a.name, b.name) == 0 && a.quantity == b.quantity;
}

int main(void) {
    struct item lamp = {.name = "Lamp", .quantity = 12};
    struct item rope = lamp;
    snprintf(rope.name, sizeof(rope.name), "%s", "Rope");

    print_item(lamp);
    print_item(rope);

    if (same_item(lamp, rope)) {
        puts("Same item");
    } else {
        printf("%s and %s are different items\n", lamp.name, rope.name);
    }
    return 0;
}
```

    Lamp: 12 in stock
    Rope: 12 in stock
    Lamp and Rope are different items

Empat perbaikannya:

1. **`;` sesudah definisi struct.**
2. **`struct item rope`**: nama tipenya dua kata.
3. **`snprintf(rope.name, sizeof(rope.name), "%s", "Rope");`**: member
   array `char` diisi seperti array `char` lainnya.
4. **`same_item(lamp, rope)`** sebagai pengganti `==`, membandingkan
   member satu per satu.

**Kesalahan umum.**

- Membuang perbandingannya supaya error-nya hilang. Soalnya meminta
  setiap fitur tetap ada.
- `strcmp(lamp.name, rope.name) == 0` sebagai seluruh pengecekan. Itu
  hanya membandingkan nama; benar kalau "barang yang sama" berarti
  "nama yang sama", tapi fungsinya harus dinamai `same_name`.
- Memperbaiki semua error di daftar sekaligus. Sebagian besar error
  putaran pertama hilang dengan dua perbaikan pertama.

## Soal 4 — Mengurutkan inventaris

**Soal.** Urutkan array of struct dengan `qsort`, menurut dua urutan
berbeda.

**Cara berpikir.** Satu array, dua fungsi pembanding. Masing-masing
dimulai seperti `compare_word_counts`: salin dua elemennya dari pointer
`const void *`. `by_price` punya dua kunci: harga dulu, nama kalau
harganya sama. `by_value` menghitung `price * quantity` untuk tiap sisi
dan membandingkan hasilnya, terbesar dulu.

**Solusi yang dikerjakan.**

```c
// Homework 31, problem 4 -- solution.
//
// Two compare functions for the same array. Each copies the two
// elements out of the const void pointers, as compare_ints does with
// int in Chapter 27. by_price breaks ties with strcmp on the names;
// by_value computes price * quantity for both and puts the larger
// first.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char name[20];
    int price;
    int quantity;
};

int by_price(const void *a, const void *b) {
    struct item left = *(const struct item *) a;
    struct item right = *(const struct item *) b;
    if (left.price < right.price) {
        return -1;
    }
    if (left.price > right.price) {
        return 1;
    }
    return strcmp(left.name, right.name);
}

int by_value(const void *a, const void *b) {
    struct item left = *(const struct item *) a;
    struct item right = *(const struct item *) b;
    int left_value = left.price * left.quantity;
    int right_value = right.price * right.quantity;
    if (left_value > right_value) {
        return -1;
    }
    if (left_value < right_value) {
        return 1;
    }
    return 0;
}

void print_items(const char *title, const struct item items[], size_t count) {
    printf("%s:\n", title);
    for (size_t i = 0; i < count; i++) {
        printf("  %-8s %4d x %2d = %5d\n", items[i].name, items[i].price, items[i].quantity,
               items[i].price * items[i].quantity);
    }
}

int main(void) {
    struct item items[5] = {
        {"Rope", 150, 4},
        {"Lamp", 900, 2},
        {"Torch", 150, 10},
        {"Map", 300, 1},
        {"Bread", 25, 30},
    };
    size_t count = sizeof(items) / sizeof(items[0]);

    qsort(items, count, sizeof(items[0]), by_price);
    print_items("By price", items, count);

    qsort(items, count, sizeof(items[0]), by_value);
    print_items("By stock value", items, count);
    return 0;
}
```

    By price:
      Bread      25 x 30 =   750
      Rope      150 x  4 =   600
      Torch     150 x 10 =  1500
      Map       300 x  1 =   300
      Lamp      900 x  2 =  1800
    By stock value:
      Lamp      900 x  2 =  1800
      Torch     150 x 10 =  1500
      Bread      25 x 30 =   750
      Rope      150 x  4 =   600
      Map       300 x  1 =   300

Rope dan Torch berharga sama, jadi `strcmp` menaruh Rope lebih dulu. Di
urutan kedua tidak ada dua nilai yang sama, jadi `by_value` tidak butuh
kunci kedua.

**Kesalahan umum.**

- `return left.price - right.price;`. Berhasil untuk harga-harga ini,
  dan gagal kalau pengurangannya overflow (Bab 27). Bandingkan dengan
  `<` dan `>`.
- `sizeof(struct item *)` atau `sizeof(items)` sebagai ukuran elemen.
  `qsort` butuh ukuran satu elemen, `sizeof(items[0])`.
- `(const int *) a` di fungsi pembanding, disalin dari `compare_ints`.
  Elemennya `struct item`, jadi pointer-nya harus
  `const struct item *`.

## Tantangan — Tanggal

**Soal.** Tambahkan sejumlah hari ke sebuah tanggal.

**Cara berpikir.** Menambah 40 hari sekaligus perlu tahu panjang setiap
bulan yang dilewati. Menambah satu hari itu mudah: harinya naik 1, dan
kalau melewati akhir bulan, ia menjadi 1 dan bulannya naik; kalau
bulannya melewati 12, ia menjadi 1 dan tahunnya naik. Jadi `next_day`
melakukan satu langkah, dan `date_add` mengulanginya. Masing-masing
menerima `struct date` by value dan mengembalikan salinan yang sudah
diubah.

`days_in_month` butuh aturan tahun kabisat: habis dibagi 4, kecuali
tahun abad, kecuali setiap 400 tahun. Dan sebelum semua itu berjalan,
input-nya harus tanggal yang nyata, jadi `valid_date` mengecek bulan
lebih dulu dan hari terhadap `days_in_month` sesudahnya.

**Solusi yang dikerjakan.**

```c
// Homework 31, challenge -- solution.
//
// next_day works on a copy and returns it: add one day, and when the
// day passes the end of the month, go to day 1 of the next month; when
// the month passes 12, go to January of the next year. date_add calls
// it days times. valid_date checks the parts before anything else uses
// them, so days_in_month never sees month 0 or 13.

#include <stdbool.h>
#include <stdio.h>

struct date {
    int year;
    int month;
    int day;
};

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int year, int month) {
    const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return DAYS[month - 1];
}

bool valid_date(struct date d) {
    if (d.year < 1 || d.month < 1 || d.month > 12 || d.day < 1) {
        return false;
    }
    return d.day <= days_in_month(d.year, d.month);
}

struct date next_day(struct date d) {
    d.day++;
    if (d.day > days_in_month(d.year, d.month)) {
        d.day = 1;
        d.month++;
        if (d.month > 12) {
            d.month = 1;
            d.year++;
        }
    }
    return d;
}

struct date date_add(struct date d, int days) {
    for (int i = 0; i < days; i++) {
        d = next_day(d);
    }
    return d;
}

void print_date(struct date d) {
    printf("%04d-%02d-%02d", d.year, d.month, d.day);
}

int main(void) {
    char line[50] = "";
    struct date start = {0};
    int days = 0;

    printf("Date (YYYY-MM-DD): ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d-%d-%d", &start.year, &start.month, &start.day) != 3 ||
        !valid_date(start)) {
        puts("Not a valid date.");
        return 1;
    }

    printf("Days to add: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d", &days) != 1 || days < 0) {
        puts("Need a whole number of at least 0.");
        return 1;
    }

    print_date(start);
    printf(" + %d days = ", days);
    print_date(date_add(start, days));
    printf("\n");
    return 0;
}
```

Dua kali jalan, lalu tanggal yang tidak ada:

    Date (YYYY-MM-DD): 2024-02-27
    Days to add: 3
    2024-02-27 + 3 days = 2024-03-01

    Date (YYYY-MM-DD): 2023-12-30
    Days to add: 40
    2023-12-30 + 40 days = 2024-02-08

    Date (YYYY-MM-DD): 2023-02-29
    Not a valid date.

- **`sscanf(line, "%d-%d-%d", &start.year, &start.month, &start.day)`**
  menulis langsung ke member-nya. `&start.year` adalah alamat member
  `year` dari `start`: `.` mengikat lebih kuat dari `&`.
- **`DAYS[month - 1]`**: bulan bernilai 1 sampai 12, indeks array 0
  sampai 11. `valid_date` memastikan fungsi ini tidak pernah dipanggil
  dengan bulan di luar rentang itu; `||` berhenti sebelum
  `days_in_month` kalau bulannya salah.
- **`print_date(date_add(start, days))`**: struct yang dikembalikan
  langsung dikirim ke fungsi berikutnya, seperti nilai kembalian lain.
- **`%04d`** mengisi tahun sampai empat digit.

`date_add` melangkah sekali per hari, cukup cepat untuk angka apa pun
yang diketik orang. Versi yang melompati bulan utuh sekaligus lebih
cepat, tapi punya lebih banyak tempat untuk kesalahan off-by-one.

**Kesalahan umum.**

- Mengecek `d.day > 31` alih-alih `days_in_month`. Maka 2023-02-30
  diterima.
- Tahun kabisat hanya sebagai `year % 4 == 0`. 1900 dan 2100 bukan
  tahun kabisat; 2000 iya.
- `void next_day(struct date d)` yang mengubah `d`. Tanggal milik
  pemanggil tidak pernah bergeser, dan loop-nya berjalan tanpa efek.

## Selesai?

Sekarang kamu bisa mendefinisikan tipe struct, menginisialisasinya
dengan designated initializer, menyalinnya dengan `=`, menaruhnya di
array dan di dalam struct lain, mengirimnya ke fungsi dan
mengembalikannya, membandingkannya member demi member, dan
mengurutkannya dengan `qsort`. Bab berikutnya, **Struct dan pointer**,
mengirim struct lewat alamatnya, menaruhnya di heap, dan mengubah
daftar yang bisa membesar dari Bab 29 menjadi satu struct.
