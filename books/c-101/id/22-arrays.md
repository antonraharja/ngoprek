# 22. Array

Program min-max di Bab 20 membaca lima suhu dan hanya menyimpan yang
terendah dan yang tertinggi. Setiap nilai hilang begitu nilai berikutnya
dibaca. Itu cukup untuk total berjalan, tapi tidak untuk pertanyaan
seperti "hari mana yang lebih hangat dari rata-rata?": rata-ratanya baru
diketahui setelah nilai terakhir, dan saat itu empat nilai pertama sudah
hilang.

Lima variabel terpisah, `day1` sampai `day5`, bisa menyimpannya, tapi
setiap baris kode yang memakainya harus ditulis lima kali, dan loop
tidak bisa menelusurinya. **Array** menyelesaikan kedua masalah itu:
satu nama untuk sejumlah tetap nilai bertipe sama, disimpan
berdampingan dan dipilih berdasarkan posisinya.

Kamu sudah memakai array sejak Bab 13: sebuah string tinggal di dalam
array `char`. Bab ini membahas array bertipe apa saja, cara membuat loop
atasnya, dan cara mengirimnya ke fungsi dari Bab 21. Contoh-contohnya ada
di `exercises/22/`.

## Mendeklarasikan array

```c
int scores[5] = {90, 85, 72, 64, 99};
```

- **`int`** adalah tipe setiap elemen. Sebuah array hanya menampung
  nilai dari satu tipe.
- **`scores`** adalah nama seluruh array.
- **`[5]`** adalah jumlah elemen. Jumlah ini ditetapkan saat program
  di-compile dan tidak pernah berubah.
- **`{90, 85, 72, 64, 99}`** adalah **daftar inisialisasi**: nilai-nilai
  awalnya, berurutan.

Setiap nilai adalah sebuah **elemen**. `scores[0]` yang pertama,
`scores[4]` yang terakhir: seperti pada string, indeks mulai dari 0,
jadi array dengan 5 elemen punya indeks 0 sampai 4. Sebuah elemen
bekerja seperti variabel `int` biasa: kamu bisa mencetaknya, mengisinya,
dan memakainya dalam hitungan. Ini `exercises/22/01-first-array.c`:

```c
// Chapter 22 example: declare an int array, read and change elements, loop over it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-array exercises/22/01-first-array.c
// Run:     ./first-array

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};

    printf("First score: %d\n", scores[0]);
    printf("Last score:  %d\n", scores[4]);

    scores[2] = 75;             // replace the third score
    scores[3] += 10;            // add 10 to the fourth score

    for (size_t i = 0; i < 5; i++) {
        printf("scores[%zu] = %d\n", i, scores[i]);
    }
    return 0;
}
```

Output:

    First score: 90
    Last score:  99
    scores[0] = 90
    scores[1] = 85
    scores[2] = 75
    scores[3] = 74
    scores[4] = 99

Loop-nya memakai bentuk dari Bab 18 untuk posisi: mulai dari 0, jalan
selama `i < 5`. Penghitungnya bertipe `size_t`, seperti untuk posisi di
string, dan dicetak dengan `%zu`. Di dalam kurung siku boleh ada ekspresi
apa saja yang menghasilkan bilangan bulat: `scores[i]`, `scores[i + 1]`,
`scores[count - 1]`.

## Inisialisasi

Ada beberapa cara memberi nilai awal pada array. Ini
`exercises/22/02-initialise.c`:

```c
// Chapter 22 example: ways to initialise an array, and counting its elements.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o initialise exercises/22/02-initialise.c
// Run:     ./initialise

#include <stdio.h>

int main(void) {
    int full[4] = {3, 1, 4, 1};
    int partial[4] = {7, 8};                // the rest become 0
    int zeros[4] = {0};                     // every element becomes 0
    double prices[] = {1.50, 2.25, 0.99};   // size taken from the list: 3

    for (size_t i = 0; i < 4; i++) {
        printf("%zu: full %d, partial %d, zeros %d\n", i, full[i], partial[i], zeros[i]);
    }

    size_t count = sizeof(prices) / sizeof(prices[0]);

    printf("sizeof(prices):    %zu\n", sizeof(prices));
    printf("sizeof(prices[0]): %zu\n", sizeof(prices[0]));
    printf("count:             %zu\n", count);

    for (size_t i = 0; i < count; i++) {
        printf("prices[%zu] = %.2f\n", i, prices[i]);
    }
    return 0;
}
```

Output:

    0: full 3, partial 7, zeros 0
    1: full 1, partial 8, zeros 0
    2: full 4, partial 0, zeros 0
    3: full 1, partial 0, zeros 0
    sizeof(prices):    24
    sizeof(prices[0]): 8
    count:             3
    prices[0] = 1.50
    prices[1] = 2.25
    prices[2] = 0.99

- **Daftar lengkap** memberi nilai ke setiap elemen.
- **Daftar yang lebih pendek** mengisi elemen-elemen pertama, dan sisanya
  menjadi `0`. `partial` mendapat `7` dan `8`, lalu dua nol.
- **`= {0}`** adalah bentuk singkat dari aturan itu: elemen pertama
  mendapat `0`, begitu juga semua yang lain. Pakai ini untuk array yang
  nanti diisi oleh program.
- **Tanpa ukuran** di dalam kurung siku: compiler menghitung daftarnya.
  `prices` punya 3 elemen.

Array yang dideklarasikan tanpa inisialisasi sama sekali, seperti
`int temps[5];`, berisi sampah, seperti variabel yang belum diinisialisasi
di Bab 11. GCC tidak selalu memberi warning saat array itu dibaca, jadi
beri setiap array nilai awal.

Daftar yang berisi lebih banyak nilai daripada ukurannya, seperti
`int a[2] = {1, 2, 3};`, mendapat warning `excess elements in array
initializer`, dan nilai yang berlebih dibuang.

## Menghitung elemen dengan `sizeof`

`sizeof` memberi ukuran seluruh array dalam byte: 3 nilai `double` yang
masing-masing 8 byte menjadi 24. Dibagi ukuran satu elemen, hasilnya
adalah jumlah elemen:

```c
size_t count = sizeof(prices) / sizeof(prices[0]);
```

Tulis ukurannya sekali saja, di deklarasi, dan biarkan baris ini
menghitung jumlahnya. Saat kamu menambahkan harga keempat ke daftar,
loop-loop-nya ikut menyesuaikan tanpa perubahan lain. Loop atas `full`,
`partial`, dan `zeros` di atas masih menulis `4`, dan harus diubah
dengan tangan.

::: note
Kenapa tidak menyimpan ukurannya di sebuah konstanta, `const int SIZE =
4;`, lalu mendeklarasikan `int zeros[SIZE] = {0};`? Di C, variabel
`const` bukan konstanta dalam arti yang dibutuhkan ukuran array, jadi
array-nya menjadi *variable-length array*, dan array seperti itu tidak
boleh punya daftar inisialisasi:

    exercises/22/02-initialise.c: In function 'main':
    exercises/22/02-initialise.c:11:23: error: variable-sized object may not be initialized except with an empty initializer
       11 |     int zeros[SIZE] = {0};
          |                       ^

Buku ini menulis ukuran array sebagai angka dan mendapatkan jumlahnya
dengan `sizeof`. Bab 25 menunjukkan `#define`, yang bisa memberi nama
pada angka seperti itu.
:::

## Mengisi array dari input

Kembali ke pertanyaan di awal bab. Ini
`exercises/22/03-above-average.c`:

```c
// Chapter 22 example: keep every value in an array, so the program can
// look at them a second time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o above-average exercises/22/03-above-average.c
// Run:     ./above-average

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int temps[5] = {0};
    size_t count = sizeof(temps) / sizeof(temps[0]);
    char line[50] = "";
    int total = 0;

    for (size_t i = 0; i < count; i++) {
        printf("Temperature on day %zu: ", i + 1);
        fgets(line, sizeof line, stdin);
        temps[i] = atoi(line);
        total += temps[i];
    }

    double average = (double) total / count;
    printf("Average: %.1f\n", average);

    for (size_t i = 0; i < count; i++) {
        if (temps[i] > average) {
            printf("Day %zu was above average: %d\n", i + 1, temps[i]);
        }
    }
    return 0;
}
```

Satu kali jalan:

    Temperature on day 1: 21
    Temperature on day 2: 25
    Temperature on day 3: 19
    Temperature on day 4: 28
    Temperature on day 5: 22
    Average: 23.0
    Day 2 was above average: 25
    Day 4 was above average: 28

Dua loop atas array yang sama:

1. Loop pertama membaca setiap jawaban ke `temps[i]` dan menambahkannya
   ke total. Array-nya mulai sebagai `{0}` dan diisi satu elemen setiap
   putaran.
2. Setelah loop, rata-ratanya diketahui. Loop kedua menelusuri lagi
   nilai-nilai yang tersimpan dan membandingkan masing-masing dengannya.

Nomor hari yang ditampilkan ke pengguna adalah `i + 1`, jadi program
menghitung hari mulai dari 1 sementara array menghitung dari 0. Cast
`(double)` menjaga pecahan rata-ratanya, seperti di Bab 20.

::: try-this
Ubah `exercises/22/03-above-average.c` supaya membaca tujuh hari, bukan
lima. Hanya satu angka di file itu yang perlu diubah. Lalu buat program
juga mencetak hari-hari yang di bawah rata-rata.
:::

## Di luar batas

`scores` punya indeks 0 sampai 4. C tidak memeriksa indeks saat program
berjalan: `scores[5]` membaca apa pun yang ada di memori tepat setelah
array, dan `scores[5] = 1;` menimpanya. Ini disebut akses **di luar
batas** (*out of bounds*). Hasilnya adalah **undefined behavior**,
seperti overflow bilangan bulat di Bab 12: program bisa mencetak nilai
yang salah, crash, atau tampak berjalan baik.

Cara paling umum sampai ke sana adalah loop dengan `<=` di tempat yang
seharusnya `<`. `exercises/22/04-off-by-one.c` sengaja punya bug itu:

```c
// Chapter 22 example: this program has a bug on purpose.
// The loop runs while i <= count, so the last round reads scores[5],
// one element past the end of the array. Compile it, run it, then
// change <= to < and run it again.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o off-by-one exercises/22/04-off-by-one.c
// Run:     ./off-by-one

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};
    size_t count = sizeof(scores) / sizeof(scores[0]);
    int total = 0;

    for (size_t i = 0; i <= count; i++) {      // BUG: should be i < count
        total += scores[i];
    }

    printf("Total: %d\n", total);
    return 0;
}
```

GCC meng-compile-nya tanpa warning, dan di sini program mencetak:

    Total: 410

Itu total yang benar dari lima skor. Putaran keenam membaca `scores[5]`,
yang kebetulan bernilai `0` di mesin ini. Dengan pengaturan compiler
lain, program lain di sekitarnya, atau mesin lain, baris yang sama bisa
membaca angka berapa saja. Program yang tampak benar belum tentu benar.

GCC bisa menemukan sebagian bug seperti ini saat mengoptimalkan program.
Opsi `-O2` menyuruh GCC membuat program lebih cepat, dan analisis
tambahan untuk itu juga menghasilkan beberapa warning:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -O2 -o off-by-one exercises/22/04-off-by-one.c
```

Output:

    exercises/22/04-off-by-one.c: In function 'main':
    exercises/22/04-off-by-one.c:17:24: warning: iteration 5 invokes undefined behavior [-Waggressive-loop-optimizations]
       17 |         total += scores[i];
          |                  ~~~~~~^~~
    exercises/22/04-off-by-one.c:16:26: note: within this loop
       16 |     for (size_t i = 0; i <= count; i++) {      // BUG: should be i < count
          |                        ~~^~~~~~~~

"Iteration 5" adalah putaran dengan `i == 5`. Indeks tetap yang melewati
ujung array tertangkap dengan cara yang sama. Dengan
`printf("After the end: %d\n", scores[5]);` ditambahkan ke
`exercises/22/01-first-array.c`, `-O2` memberi:

    exercises/22/01-first-array.c: In function 'main':
    exercises/22/01-first-array.c:12:5: warning: array subscript 5 is above array bounds of 'int[5]' [-Warray-bounds=]
       12 |     printf("After the end: %d\n", scores[5]);
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    exercises/22/01-first-array.c:8:9: note: while referencing 'scores'
        8 |     int scores[5] = {90, 85, 72, 64, 99};
          |         ^~~~~~

Tanpa `-O2`, kedua warning itu tidak muncul. Dan dengan `-O2` pun, GCC
hanya melihat indeks yang bisa ia hitung saat compile; indeks yang
diketik pengguna tidak pernah diperiksa. Jadi perlindungan yang
sebenarnya adalah bentuk loop-nya: mulai dari `0`, uji `i < count`, dan
ambil `count` dari `sizeof`. Bab 30 menunjukkan alat yang menangkap
akses di luar batas saat program berjalan.

::: try-this
Compile `exercises/22/04-off-by-one.c` dengan dan tanpa `-O2`. Lalu
perbaiki loop-nya dan compile lagi dengan `-O2`: warning-nya hilang.
:::

## Array tidak bisa di-assign

Bab 13 menunjukkan bahwa `=` tidak bisa memasukkan teks baru ke array
`char`. Hal yang sama berlaku untuk semua array: `copy = original;` tidak
bisa di-compile, meskipun kedua array punya tipe dan ukuran yang sama.
Salin elemennya satu per satu. Ini `exercises/22/05-copy.c`:

```c
// Chapter 22 example: copy an array one element at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/22/05-copy.c
// Run:     ./copy

#include <stdio.h>

int main(void) {
    int original[4] = {10, 20, 30, 40};
    int copy[4] = {0};
    size_t count = sizeof(original) / sizeof(original[0]);

    for (size_t i = 0; i < count; i++) {
        copy[i] = original[i];
    }

    copy[0] = 99;               // changes only the copy

    for (size_t i = 0; i < count; i++) {
        printf("original[%zu] = %d, copy[%zu] = %d\n", i, original[i], i, copy[i]);
    }
    return 0;
}
```

Output:

    original[0] = 10, copy[0] = 99
    original[1] = 20, copy[1] = 20
    original[2] = 30, copy[2] = 30
    original[3] = 40, copy[3] = 40

Setelah loop, kedua array terpisah: mengubah `copy[0]` tidak menyentuh
`original`. Mengganti loop dengan `copy = original;` memberi:

    exercises/22/05-copy.c: In function 'main':
    exercises/22/05-copy.c:12:10: error: assignment to expression with array type
       12 |     copy = original;
          |          ^

"Expression with array type" adalah array `copy`. Dengan alasan yang
sama, `==` tidak bisa membandingkan dua array (Bab 16 menunjukkan
warning-nya untuk string). Untuk membandingkan, buat loop atas
elemen-elemennya dan bandingkan berpasangan.

## Mengirim array ke fungsi

Fungsi yang bekerja dengan array menerimanya sebagai parameter dengan
kurung siku kosong, dan **jumlah elemennya sebagai parameter kedua**. Ini
`exercises/22/06-functions.c`:

```c
// Chapter 22 example: pass an array and its element count to functions.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o functions exercises/22/06-functions.c
// Run:     ./functions

#include <stdio.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("\n");
}

int sum(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    int weekend[2] = {9, 1};
    size_t week_count = sizeof(week) / sizeof(week[0]);
    size_t weekend_count = sizeof(weekend) / sizeof(weekend[0]);

    print_values(week, week_count);
    printf("Sum: %d\n", sum(week, week_count));

    print_values(weekend, weekend_count);
    printf("Sum: %d\n", sum(weekend, weekend_count));
    return 0;
}
```

Output:

    3, 5, 2, 8, 6, 4, 7
    Sum: 35
    9, 1
    Sum: 10

- **`const int values[]`** mendeklarasikan parameter yang menerima array
  `int`. Kurung sikunya tetap kosong: fungsi ini menerima array dengan
  panjang berapa pun. `const` berjanji bahwa fungsi hanya membaca
  elemennya (lebih lanjut di bawah).
- **`size_t count`** memberi tahu fungsi ada berapa elemen.
- **Pemanggilannya** mengirim array dengan namanya, tanpa kurung siku:
  `sum(week, week_count)`.

Dua fungsi yang sama bekerja untuk `week`, dengan 7 elemen, dan
`weekend`, dengan 2. Karena itulah jumlahnya menjadi parameter.

Kenapa fungsinya tidak menghitung jumlahnya sendiri dengan `sizeof`?
Karena fungsi tidak menerima array itu sendiri. Ia hanya menerima di
mana array itu dimulai, jadi `sizeof` di dalam fungsi mengukur itu,
bukan array-nya. GCC memberi warning kalau kamu mencobanya. Dengan
`printf("sizeof(values): %zu\n", sizeof(values));` sebagai baris pertama
`print_values`:

    exercises/22/06-functions.c: In function 'print_values':
    exercises/22/06-functions.c:8:43: warning: 'sizeof' on array function parameter 'values' will return size of 'const int *' [-Wsizeof-array-argument]
        8 |     printf("sizeof(values): %zu\n", sizeof(values));
          |                                           ^
    exercises/22/06-functions.c:7:29: note: declared here
        7 | void print_values(const int values[], size_t count) {
          |                   ~~~~~~~~~~^~~~~~~~

dan program mencetak `sizeof(values): 8` untuk kedua array, yang 7
elemen maupun yang 2. `const int *` adalah *pointer*, yang diperkenalkan
di Bab 26; Bab 27 menjelaskan kenapa array berubah menjadi pointer saat
dikirim. Untuk sekarang aturannya: **`sizeof(a) / sizeof(a[0])` hanya
berlaku di tempat array itu dideklarasikan.** Hitung jumlahnya di sana
dan kirimkan.

::: try-this
Tambahkan array ketiga ke `exercises/22/06-functions.c`, `int month[]`
dengan sepuluh angka bebas, lalu cetak isinya dan jumlahnya dengan dua
fungsi yang sama.
:::

## Fungsi bisa mengubah array milik pemanggil

Bab 21 menunjukkan bahwa fungsi mendapat salinan setiap argumen:
mengubah parameter `int` tidak mengubah variabel milik pemanggil. Array
berbeda. Karena fungsi menerima di mana array dimulai, ia bekerja
langsung pada elemen milik pemanggil, bukan pada salinan. Ini
`exercises/22/07-change-caller.c`:

```c
// Chapter 22 example: a function can change the elements of the
// caller's array, but not the caller's int variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o change-caller exercises/22/07-change-caller.c
// Run:     ./change-caller

#include <stdio.h>

void add_bonus_to_one(int score, int bonus) {
    score += bonus;
    printf("Inside add_bonus_to_one: %d\n", score);
}

void add_bonus(int values[], size_t count, int bonus) {
    for (size_t i = 0; i < count; i++) {
        values[i] += bonus;
    }
}

int main(void) {
    int single = 70;
    int scores[3] = {70, 82, 64};

    add_bonus_to_one(single, 5);
    printf("single after the call: %d\n", single);

    add_bonus(scores, 3, 5);
    printf("scores after the call: %d, %d, %d\n", scores[0], scores[1], scores[2]);
    return 0;
}
```

Output:

    Inside add_bonus_to_one: 75
    single after the call: 70
    scores after the call: 75, 87, 69

`add_bonus_to_one` mengubah salinan `single` miliknya sendiri, dan
`single` milik pemanggil tetap 70. `add_bonus` mengubah `scores` milik
pemanggil. Itu berguna: sebuah fungsi bisa mengisi, mengurutkan, atau
merapikan array untuk pemanggilnya, seperti yang berkali-kali dilakukan
bab berikutnya. Artinya juga, setiap fungsi yang kamu kirimi array
*bisa* mengubahnya. Bab 27 menjelaskan apa yang terjadi di baliknya.

Untuk itulah `const`. `print_values` dan `sum` di atas menerima
`const int values[]`, yang berarti "fungsi ini tidak mengubah
elemennya". Kalau fungsinya tetap mencoba, misalnya dengan
`values[i] = 0;` di dalam loop `sum`, GCC berhenti:

    exercises/22/06-functions.c: In function 'sum':
    exercises/22/06-functions.c:21:19: error: assignment of read-only location '*(values + (sizetype)(i * 4))'
       21 |         values[i] = 0;
          |                   ^

Lokasinya ditulis dalam bentuk pointer dari Bab 27; maksudnya
`values[i]`. "Read-only" adalah `const`-nya. Tulis `const` pada setiap
parameter array yang elemennya hanya dibaca oleh fungsi, dan jangan
tulis kalau mengubahnya memang tugas fungsi itu, seperti pada
`add_bonus`.

## Kembali ke string

String adalah array `char`, jadi semua hal di atas berlaku untuknya.
Fungsi menerimanya sebagai `char text[]`, atau `const char text[]` kalau
fungsi hanya membaca teksnya. Ada satu perbedaan: string membawa ujungnya
sendiri, yaitu `'\0'`. Fungsi yang membaca string tidak butuh jumlah; ia
melakukan loop sampai `'\0'`, seperti loop-loop di Bab 18. Ini
`exercises/22/08-string-functions.c`:

```c
// Chapter 22 example: a string is a char array, so functions take it
// the same way. The '\0' marks the end, so no count is needed to read it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o string-functions exercises/22/08-string-functions.c
// Run:     ./string-functions

#include <ctype.h>
#include <stdio.h>

size_t count_char(const char text[], char wanted) {
    size_t count = 0;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == wanted) {
            count++;
        }
    }
    return count;
}

void make_upper(char text[]) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = toupper(text[i]);
    }
}

void make_greeting(char out[], size_t size, const char name[]) {
    snprintf(out, size, "Hello, %s!", name);
}

int main(void) {
    char name[20] = "Keiko Tanaka";
    char greeting[40] = "";

    printf("'a' appears %zu times in %s\n", count_char(name, 'a'), name);

    make_upper(name);
    printf("%s\n", name);

    make_greeting(greeting, sizeof(greeting), name);
    puts(greeting);
    return 0;
}
```

Output:

    'a' appears 3 times in Keiko Tanaka
    KEIKO TANAKA
    Hello, KEIKO TANAKA!

- **`count_char`** hanya membaca, jadi parameternya `const char text[]`.
- **`make_upper`** mengubah teks milik pemanggil di tempat, seperti
  `add_bonus` mengubah skor milik pemanggil. Tanpa `const`.
- **`make_greeting`** menulis string baru ke `out`. Membaca berhenti di
  `'\0'`, tapi menulis harus berhenti di ujung array, dan fungsi tidak
  bisa mengetahuinya dengan `sizeof`. Jadi pemanggil mengirim ukurannya,
  `sizeof(greeting)`, dan `snprintf` memakainya sebagai batas (Bab 14).

Itulah aturan umum untuk teks: **fungsi yang membaca string hanya butuh
string-nya; fungsi yang menulis ke array `char` butuh array-nya dan
ukurannya.** `fgets(line, sizeof line, stdin)` dari Bab 15 mengikuti
aturan yang sama: array-nya dan ukurannya.

Ini juga menjawab hal yang dibiarkan terbuka di Bab 21: fungsi seperti
`read_in_range` sekarang bisa menerima teks pertanyaannya sebagai
parameter, `const char prompt[]`, dan pemanggilannya bisa mengirim
string literal: `read_in_range("Level (1 to 99): ", 1, 99)`.

::: try-this
Tambahkan fungsi `void make_lower(char text[])` ke
`exercises/22/08-string-functions.c` dan panggil setelah salamnya. Lalu
coba ubah `count_char` supaya juga mengubah `text[i]`, dan baca
error-nya.
:::

## PR

File PR ada di `exercises/22/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Ganti bagian `TODO` dengan kodemu sendiri.

::: homework
### Soal 1 — Langkah harian

Buka `exercises/22/homework/01-steps.c`. Sebuah array menyimpan jumlah
langkah setiap hari dalam satu minggu. Cetak satu baris per hari,
bernomor mulai dari 1, lalu total dan rata-ratanya dengan satu desimal.
Dua baris terakhirnya:

    Total: 52600
    Average: 7514.3

Dapatkan jumlah hari dengan `sizeof`.

### Soal 2 — Urutan terbalik

Buka `exercises/22/homework/02-reverse-order.c`. Baca lima bilangan bulat,
satu per baris, ke dalam sebuah array, lalu cetak dengan urutan terbalik.
Untuk 3, 8, 1, 9, dan 4 baris terakhirnya:

    Reversed: 4 9 1 8 3

### Soal 3 — Menghitung yang di atas batas

Buka `exercises/22/homework/03-count-above.c`. Tulis fungsi
`size_t count_above(const int values[], size_t count, int limit)` yang
mengembalikan berapa elemen yang lebih besar dari `limit`. Panggil untuk
dua array di file itu, yang panjangnya berbeda:

    Morning: 3 above 50
    Evening: 1 above 50

### Soal 4 — Huruf kapital di awal kata

Buka `exercises/22/homework/04-capitalise.c`. Tulis fungsi
`void capitalise(char text[])` yang membuat huruf pertama setiap kata
menjadi huruf besar dan huruf lainnya huruf kecil, di dalam array milik
pemanggil. Untuk `keIKo ana TANAKA` program mencetak:

    Keiko Ana Tanaka

### Tantangan — Jumlah tiap huruf

Buka `exercises/22/homework/05-letter-counts.c`. Baca satu baris dan
hitung berapa kali setiap huruf muncul, tanpa membedakan huruf besar dan
kecil, di dalam `int counts[26]`: satu penghitung per huruf, `counts[0]`
untuk `a`. Lalu cetak setiap huruf yang muncul setidaknya sekali. Untuk
`Keiko Tanaka`:

    a: 3
    e: 1
    i: 1
    k: 3
    n: 1
    o: 1
    t: 1

Petunjuk: kode `'a'` sampai `'z'` berurutan, jadi `c - 'a'` bernilai 0
untuk `'a'` dan 25 untuk `'z'`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](22-arrays-solutions.html).
