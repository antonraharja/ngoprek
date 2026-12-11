# 27. Pointer dan array

Bab 22 meninggalkan beberapa pertanyaan. Kenapa fungsi yang menerima
array melihat elemen milik pemanggil dan bukan salinannya? Kenapa
`sizeof` pada parameter array menghasilkan 8, ukuran sebuah pointer?
Kenapa GCC menulis `values[i]` sebagai `*(values + (sizetype)(i * 4))`
di pesan error? Dan Bab 15 bertanya kenapa `scanf` butuh `&` untuk
`int` tapi tidak untuk array `char`.

Jawaban keempatnya: di hampir setiap ekspresi, nama array mewakili
**pointer ke elemen pertamanya**. Bab ini menunjukkan apa artinya, cara
memindahkan pointer di sepanjang array, dan cara mengurutkan array apa
pun dengan fungsi library `qsort`. Contoh-contohnya ada di
`exercises/27/`.

## Nama array menjadi pointer

Elemen-elemen sebuah array terletak berdampingan di memori, tanpa
celah. Saat kamu memakai nama array di dalam ekspresi, C mengubahnya
menjadi alamat elemen 0. Ini disebut **array decay**: array "meluruh"
menjadi pointer. Ini `exercises/27/01-decay.c`:

```c
// Chapter 27 example: an array name used in an expression becomes a
// pointer to its first element.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o decay exercises/27/01-decay.c
// Run:     ./decay

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};
    int *p = scores;            // the same as p = &scores[0]

    printf("scores:     %p\n", (void *) scores);
    printf("&scores[0]: %p\n", (void *) &scores[0]);
    printf("p:          %p\n", (void *) p);

    printf("*p = %d, p[1] = %d, p[4] = %d\n", *p, p[1], p[4]);
    p[1] = 80;                  // changes scores[1]
    printf("scores[1] = %d\n", scores[1]);

    printf("sizeof(scores): %zu\n", sizeof(scores));
    printf("sizeof(p):      %zu\n", sizeof(p));
    return 0;
}
```

Satu kali jalan (alamatnya berbeda setiap kali):

    scores:     0x7ffeabb4aec0
    &scores[0]: 0x7ffeabb4aec0
    p:          0x7ffeabb4aec0
    *p = 90, p[1] = 85, p[4] = 99
    scores[1] = 80
    sizeof(scores): 20
    sizeof(p):      8

- **`int *p = scores;`** tidak butuh `&`. `scores` menjadi `&scores[0]`,
  sebuah `int *`, dan ketiga alamat yang dicetak sama.
- **`p[1]`** bekerja pada pointer sama seperti pada array, dan
  `p[1] = 80` mengubah `scores[1]`: `p` menunjuk ke dalam `scores`; ia
  bukan salinan.
- **`sizeof(scores)`** bernilai 20, seluruh array. `sizeof` adalah salah
  satu tempat di mana array *tidak* meluruh; `&scores` adalah tempat
  yang lain. `sizeof(p)` adalah ukuran pointer-nya, 8.

Ini menjelaskan dua aturan dari Bab 22. `copy = original;` tidak bisa
menyalin array: `original` di kanan menjadi alamat, dan `copy` di kiri
bukan variabel pointer yang bisa menerimanya. Array adalah
elemen-elemennya sendiri, dan C tidak punya `=` untuk semuanya
sekaligus. Dan `sizeof(a) / sizeof(a[0])` hanya berlaku di tempat array
itu sendiri dideklarasikan: di tempat lain kamu hanya punya pointer.

## Aritmetika pointer

Pointer ke sebuah elemen bisa dipindahkan di sepanjang array dengan `+`
dan `-`. `p + 1` bukan byte berikutnya, melainkan **elemen
berikutnya**: compiler mengalikannya dengan ukuran elemen. Untuk
`int *` itu 4 byte lebih jauh, untuk `double *` 8 byte. Ini
`exercises/27/02-arithmetic.c`:

```c
// Chapter 27 example: pointer arithmetic counts in elements, not bytes.
// a[i] is the same as *(a + i).
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o arithmetic exercises/27/02-arithmetic.c
// Run:     ./arithmetic

#include <stdio.h>

int main(void) {
    int numbers[4] = {10, 20, 30, 40};
    double prices[4] = {1.50, 2.25, 0.99, 4.00};

    for (size_t i = 0; i < 4; i++) {
        printf("numbers + %zu = %p, *(numbers + %zu) = %d, numbers[%zu] = %d\n",
               i, (void *) (numbers + i), i, *(numbers + i), i, numbers[i]);
    }
    for (size_t i = 0; i < 4; i++) {
        printf("prices + %zu = %p, *(prices + %zu) = %.2f\n",
               i, (void *) (prices + i), i, *(prices + i));
    }

    int *first = &numbers[0];
    int *last = &numbers[3];
    printf("last - first = %td elements\n", last - first);
    return 0;
}
```

Satu kali jalan:

    numbers + 0 = 0x7ffec8581750, *(numbers + 0) = 10, numbers[0] = 10
    numbers + 1 = 0x7ffec8581754, *(numbers + 1) = 20, numbers[1] = 20
    numbers + 2 = 0x7ffec8581758, *(numbers + 2) = 30, numbers[2] = 30
    numbers + 3 = 0x7ffec858175c, *(numbers + 3) = 40, numbers[3] = 40
    prices + 0 = 0x7ffec8581760, *(prices + 0) = 1.50
    prices + 1 = 0x7ffec8581768, *(prices + 1) = 2.25
    prices + 2 = 0x7ffec8581770, *(prices + 2) = 0.99
    prices + 3 = 0x7ffec8581778, *(prices + 3) = 4.00
    last - first = 3 elements

Alamat `int` naik 4 (`...50`, `...54`, `...58`, `...5c`), alamat
`double` naik 8. Programnya selalu hanya menambah 1.

`*(numbers + i)` dan `numbers[i]` memberi nilai yang sama di setiap
baris. Itu bukan kebetulan: **`a[i]` didefinisikan sebagai
`*(a + i)`**. Kurung siku adalah cara singkat untuk menulis "maju `i`
elemen dari `a`, lalu ambil elemen di sana". Jadi indeks bekerja pada
pointer apa pun ke dalam array, dan indeks array sebenarnya adalah jarak
dari awal.

Sekarang pesan error dari Bab 22 bisa dibaca:

    error: assignment of read-only location '*(values + (sizetype)(i * 4))'

GCC menulis `values[i]` dalam bentuk panjangnya, dengan perkalian
dengan ukuran elemen, 4, ditulis terang-terangan. `sizetype` adalah
nama GCC sendiri untuk tipe yang dipakainya untuk ukuran.

**Mengurangkan** dua pointer ke dalam array yang sama menghasilkan
jumlah elemen di antara keduanya: `last - first` bernilai 3. Hasilnya
bertipe `ptrdiff_t`, bilangan bulat bertanda, dicetak dengan `%td`.

Aritmetika pointer hanya valid di dalam satu array, ditambah posisi
**satu setelah elemen terakhir**, yang boleh dihitung dan dibandingkan
tapi tidak boleh di-dereference. Lebih jauh dari itu sudah di luar
batas, dengan undefined behavior yang sama seperti `scores[5]` di Bab
22.

::: try-this
Tambahkan `char letters[4] = "abc";` ke `exercises/27/02-arithmetic.c`
dan cetak `letters + i` untuk `i` dari 0 sampai 3. Alamat-alamat ini
naik berapa?
:::

## Parameter array adalah pointer

Saat array dikirim ke fungsi, ia meluruh seperti di tempat lain:
fungsinya menerima alamat elemen 0. Karena itulah C membolehkan dua
cara menulis parameternya, dan **artinya persis sama**:

```c
int sum(const int values[], size_t count)
int sum(const int *values, size_t count)
```

Kurung siku adalah pengingat bagi pembaca bahwa yang diharapkan adalah
array; compiler mengubah `const int values[]` menjadi
`const int *values`. Ini `exercises/27/03-parameters.c`:

```c
// Chapter 27 example: int values[] and int *values are the same
// parameter. The function receives a pointer to the first element.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parameters exercises/27/03-parameters.c
// Run:     ./parameters

#include <stdio.h>

int sum_brackets(const int values[], size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int sum_pointer(const int *values, size_t count) {
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int week[7] = {3, 5, 2, 8, 6, 4, 7};
    size_t count = sizeof(week) / sizeof(week[0]);

    printf("sum_brackets: %d\n", sum_brackets(week, count));
    printf("sum_pointer:  %d\n", sum_pointer(week, count));

    // Only the last three days: start at element 4.
    printf("Last three:   %d\n", sum_pointer(week + 4, 3));
    printf("Last three:   %d\n", sum_brackets(&week[4], 3));
    return 0;
}
```

Output:

    sum_brackets: 35
    sum_pointer:  35
    Last three:   17
    Last three:   17

- **Kedua fungsi** menerima pemanggilan yang sama dan memberi hasil yang
  sama. Badan `sum_pointer` juga memakai `values[i]`: indeks bekerja
  pada pointer.
- **`week + 4`** dan **`&week[4]`** adalah alamat yang sama. Fungsi yang
  menerimanya melihat array yang dimulai di `week[4]`; dengan jumlah 3
  ia menjumlahkan 6, 4, dan 7. Bagian mana pun dari array bisa dikirim
  dengan cara ini.

Inilah yang terjadi di balik `add_bonus` di Bab 22: fungsinya menerima
alamat elemen pertama milik pemanggil, jadi `values[i] += bonus` adalah
`*(values + i) += bonus`, perubahan pada elemen milik pemanggil.
Parameter pointer seperti di Bab 26, hanya ditulis dengan kurung siku.

Ini juga alasan `sizeof` tidak bisa menghitung elemen di dalam fungsi.
`sizeof(values)` mengukur pointer-nya. Dengan
`printf("sizeof(values): %zu\n", sizeof(values));` sebagai baris pertama
`sum_brackets`, GCC memberi warning seperti di Bab 22:

    exercises/27/03-parameters.c: In function 'sum_brackets':
    exercises/27/03-parameters.c:9:43: warning: 'sizeof' on array function parameter 'values' will return size of 'const int *' [-Wsizeof-array-argument]
        9 |     printf("sizeof(values): %zu\n", sizeof(values));
          |                                           ^
    exercises/27/03-parameters.c:8:28: note: declared here
        8 | int sum_brackets(const int values[], size_t count) {
          |                  ~~~~~~~~~~^~~~~~~~

Dengan `printf("elements: %zu\n", sizeof(values) / sizeof(values[0]));`
juga ditambahkan sebagai baris pertama `sum_pointer`, bentuk pointer
mendapat warning lain:

    exercises/27/03-parameters.c: In function 'sum_pointer':
    exercises/27/03-parameters.c:18:46: warning: division 'sizeof (const int *) / sizeof (int)' does not compute the number of array elements [-Wsizeof-pointer-div]
       18 |     printf("elements: %zu\n", sizeof(values) / sizeof(values[0]));
          |                                              ^
    exercises/27/03-parameters.c:17:28: note: first 'sizeof' operand was declared here
       17 | int sum_pointer(const int *values, size_t count) {
          |                 ~~~~~~~~~~~^~~~~~

dan mencetak `elements: 2`: 8 byte pointer dibagi 4 byte `int`. Jumlah
elemennya harus datang dari pemanggil.

**Bentuk mana yang ditulis?** Buku ini tetap memakai `const int values[]`
untuk parameter yang menerima seluruh array, karena bentuk itu berkata
"array" kepada pembaca, dan memakai `const int *` untuk pointer yang
dipindahkan di sepanjang array, seperti di bagian berikutnya. Keduanya
bisa dipakai untuk kedua kasus.

## Menelusuri array dengan pointer

Alih-alih indeks, sebuah loop bisa memindahkan pointer dari elemen ke
elemen. Loop berhenti di posisi satu setelah elemen terakhir,
`values + count`. Ini `exercises/27/04-walk.c`:

```c
// Chapter 27 example: walk through an array with a pointer instead of
// an index. The loop stops when the pointer reaches one past the end.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o walk exercises/27/04-walk.c
// Run:     ./walk

#include <stdio.h>

void print_values(const int *values, size_t count) {
    const int *end = values + count;
    for (const int *p = values; p < end; p++) {
        printf("%d ", *p);
    }
    printf("\n");
}

void add_bonus(int *values, size_t count, int bonus) {
    int *end = values + count;
    for (int *p = values; p < end; p++) {
        *p += bonus;
    }
}

const int *find_highest(const int *values, size_t count) {
    const int *highest = values;
    for (const int *p = values + 1; p < values + count; p++) {
        if (*p > *highest) {
            highest = p;
        }
    }
    return highest;
}

int main(void) {
    int scores[6] = {70, 82, 64, 91, 58, 77};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    print_values(scores, count);
    add_bonus(scores, count, 5);
    print_values(scores, count);

    const int *best = find_highest(scores, count);
    printf("Highest: %d at index %td\n", *best, best - scores);
    return 0;
}
```

Output:

    70 82 64 91 58 77 
    75 87 69 96 63 82 
    Highest: 96 at index 3

- **`p++`** memajukan pointer satu elemen, seperti `i++` memajukan
  indeks. Yang berubah `p`, bukan elemennya.
- **`p < end`** membandingkan dua pointer ke dalam array yang sama:
  yang lebih dekat ke awal lebih kecil. `<`, `<=`, `>`, dan `>=` hanya
  terdefinisi untuk pointer ke dalam array yang sama (atau satu setelah
  ujungnya); membandingkan pointer ke dua variabel berbeda dengan `<`
  adalah undefined behavior. `==` dan `!=` bekerja untuk dua pointer
  bertipe sama mana pun, dan untuk pointer dengan `NULL`.
- **`end`** adalah posisi satu setelah elemen terakhir. Ia dibandingkan,
  tidak pernah di-dereference.
- **`const int *`** di `print_values` dan `find_highest` berarti
  "membaca elemen", seperti `const int values[]` dulu. `add_bonus`
  mengubahnya, jadi ia menerima `int *`.
- **`find_highest` mengembalikan pointer** ke elemen tertinggi. Itu
  aman: elemennya milik array pemanggil, yang masih ada setelah fungsi
  selesai. Bab 26 hanya melarang alamat variabel lokal milik fungsi itu
  sendiri. Pemanggil mendapat nilainya dengan `*best` dan indeksnya
  dengan `best - scores`.

Indeks dan pointer mengerjakan tugas yang sama di sini. Pakai yang lebih
jelas dibaca; untuk sebagian besar loop di buku ini itu tetap indeks.
Loop pointer muncul di kode library, di fungsi string (Bab 28), dan
setiap kali fungsi harus bekerja pada "elemen dari sini sampai sana".

::: try-this
Tambahkan `const int *find_lowest(const int *values, size_t count)` ke
`exercises/27/04-walk.c` dan cetak skor terendah beserta indeksnya.
:::

## Kenapa array `char` tidak memakai `&` di `scanf`

Bab 15 berkata: tulis `&` sebelum variabel `int` atau `double` yang
dikirim ke `scanf`, dan jangan tulis untuk array `char`. Kedua aturan
itu berakar pada hal yang sama: `scanf` dan `sscanf` butuh **alamat**
untuk menyimpan.

- Untuk `int age`, nilai `age` bukan alamat, jadi pemanggilannya
  mengirim `&age`, sebuah `int *`.
- Untuk `char name[20]`, nama `name` sudah meluruh menjadi `&name[0]`,
  sebuah `char *`: alamat tempat karakter pertama disimpan.

Ini `exercises/27/05-read-name.c`:

```c
// Chapter 27 example: why sscanf and scanf need & for an int but not
// for a char array. The array name already is an address.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-name exercises/27/05-read-name.c
// Run:     ./read-name

#include <stdio.h>

int main(void) {
    char line[50] = "";
    char name[20] = "";
    int age = 0;

    printf("Name and age: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%19s %d", name, &age) != 2) {
        puts("Please type a name and a number.");
        return 1;
    }
    printf("%s is %d.\n", name, age);
    return 0;
}
```

Dua kali jalan:

    Name and age: Keiko 34
    Keiko is 34.

    Name and age: Keiko
    Please type a name and a number.

`fgets(line, sizeof line, stdin)` mengikuti aturan yang sama: `line`
dikirim tanpa `&`, dan `fgets` menyimpan ke dalamnya lewat alamat itu.

Kalau `&name` tetap ditulis, muncul warning:

    exercises/27/05-read-name.c: In function 'main':
    exercises/27/05-read-name.c:16:26: warning: format '%s' expects argument of type 'char *', but argument 3 has type 'char (*)[20]' [-Wformat=]
       16 |     if (sscanf(line, "%19s %d", &name, &age) != 2) {
          |                       ~~~^      ~~~~~
          |                          |      |
          |                          char * char (*)[20]

`&name` adalah salah satu dari dua tempat di mana array tidak meluruh.
Ia menghasilkan alamat seluruh array, bertipe `char (*)[20]`, "pointer
ke array berisi 20 `char`". Angkanya sama dengan `&name[0]`, jadi
programnya kebetulan berjalan, tapi tipenya salah. Perbaiki warning-nya:
hilangkan `&`.

## Mengurutkan dengan `qsort`

Bab 23 mengurutkan dengan selection sort, yang ditulis untuk satu tipe
array dan satu urutan. Library C punya fungsi pengurutan umum, `qsort`,
dideklarasikan di `<stdlib.h>`. Ia mengurutkan array bertipe apa pun,
dengan urutan apa pun, dan jauh lebih cepat untuk array besar.
Deklarasinya:

```c
void qsort(void *base, size_t count, size_t size,
           int (*compare)(const void *, const void *));
```

Empat argumennya:

- **`base`**: array-nya. Tipe `void *` berarti "alamat dari apa saja".
  `qsort` tidak tahu tipe elemennya, jadi ia menerima pointer apa pun,
  dan array `int` meluruh menjadi `int *`, yang berubah menjadi
  `void *` tanpa cast. Cast `(void *)` untuk `%p` di Bab 26 memakai tipe
  yang sama.
- **`count`**: jumlah elemen.
- **`size`**: ukuran satu elemen dalam byte, `sizeof(numbers[0])`.
  Dengan alamat dan ukuran itu, `qsort` bisa menemukan dan memindahkan
  setiap elemen tanpa tahu isinya.
- **`compare`**: sebuah **fungsi** yang dipanggil `qsort` setiap kali
  ia perlu tahu mana dari dua elemen yang lebih dulu. Kamu yang
  menulisnya, dan mengirim namanya.

Fungsi pembanding selalu berbentuk seperti ini:

```c
int compare_ints(const void *a, const void *b)
```

`qsort` mengirim alamat dua elemen kepadanya, sebagai `const void *`.
Fungsi itu mengembalikan bilangan negatif kalau elemen di `a` harus
lebih dulu, bilangan positif kalau elemen di `b` harus lebih dulu, dan
0 kalau keduanya sama, seperti `strcmp` (Bab 14). Ini
`exercises/27/06-qsort.c`:

```c
// Chapter 27 example: sort with qsort from <stdlib.h>. qsort calls a
// comparison function that we write and pass to it by name.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o qsort exercises/27/06-qsort.c
// Run:     ./qsort

#include <stdio.h>
#include <stdlib.h>

void print_values(const int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");
}

// Negative when a comes first, positive when b comes first, 0 when equal.
int compare_ints(const void *a, const void *b) {
    int x = *(const int *) a;
    int y = *(const int *) b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

int compare_ints_descending(const void *a, const void *b) {
    return compare_ints(b, a);
}

int main(void) {
    int numbers[8] = {29, 10, 14, 37, 13, 5, 37, -4};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    print_values(numbers, count);

    qsort(numbers, count, sizeof(numbers[0]), compare_ints);
    print_values(numbers, count);

    qsort(numbers, count, sizeof(numbers[0]), compare_ints_descending);
    print_values(numbers, count);
    return 0;
}
```

Output:

    29 10 14 37 13 5 37 -4 
    -4 5 10 13 14 29 37 37 
    37 37 29 14 13 10 5 -4 

**Di dalam `compare_ints`.** `void *` tidak bisa di-dereference: ia
tidak punya tipe elemen, jadi `*a` tidak tahu berapa byte yang harus
dibaca. Fungsinya tahu bahwa elemennya `int`, jadi ia mengembalikan
pointer itu ke tipe aslinya, `(const int *) a`, lalu men-dereference
hasilnya: `*(const int *) a` adalah `int` di `a`. Lalu ia membandingkan
kedua nilai dan mengembalikan -1, 1, atau 0.

**`compare_ints` tanpa `()`.** Di
`qsort(numbers, count, sizeof(numbers[0]), compare_ints)`, fungsinya
tidak dipanggil; namanya yang dikirim, sebagai **pointer ke fungsi**.
`qsort` memanggilnya lewat pointer itu, sesering yang ia butuhkan.
Bagian deklarasi yang aneh, `int (*compare)(const void *, const void *)`,
adalah tipe pointer seperti itu: "pointer ke fungsi yang menerima dua
`const void *` dan mengembalikan `int`". Kamu cukup menulis fungsi yang
cocok dengannya.

**Urutan menurun** hanya butuh fungsi pembanding kedua.
`compare_ints_descending` memanggil `compare_ints` dengan `a` dan `b`
ditukar, jadi setiap jawabannya terbalik.

Fungsi pembanding harus persis cocok dengan tipe itu. Fungsi yang
menerima parameter `const int *`, yang terasa lebih wajar, ditolak:

    exercises/27/06-qsort.c: In function 'main':
    exercises/27/06-qsort.c:39:47: error: passing argument 4 of 'qsort' from incompatible pointer type [-Wincompatible-pointer-types]
       39 |     qsort(numbers, count, sizeof(numbers[0]), compare_ints);
          |                                               ^~~~~~~~~~~~
          |                                               |
          |                                               int (*)(const int *, const int *)
    In file included from exercises/27/06-qsort.c:7:
    /usr/include/stdlib.h:999:34: note: expected '__compar_fn_t' {aka 'int (*)(const void *, const void *)'} but argument is of type 'int (*)(const int *, const int *)'
      999 |                    __compar_fn_t __compar) __nonnull ((1, 4));
          |                    ~~~~~~~~~~~~~~^~~~~~~~
    exercises/27/06-qsort.c:17:5: note: 'compare_ints' declared here
       17 | int compare_ints(const int *a, const int *b) {
          |     ^~~~~~~~~~~~
    /usr/include/stdlib.h:970:15: note: '__compar_fn_t' declared here
      970 | typedef int (*__compar_fn_t) (const void *, const void *);
          |               ^~~~~~~~~~~~~

Pesan-pesannya menunjuk ke `/usr/include/stdlib.h`, tempat glibc
mendeklarasikan `qsort`; `__compar_fn_t` adalah nama glibc untuk tipe
pointer fungsi itu. Baris yang penting adalah note pertama: yang
diharapkan `int (*)(const void *, const void *)`.

::: warn
Jalan pintas yang sering dipakai adalah `return x - y;` di fungsi
pembanding. Cara itu gagal kalau pengurangannya overflow: untuk `x` =
2000000000 dan `y` = -2000000000 selisihnya tidak muat di `int`, dan
hasilnya bisa menjadi negatif. Bandingkan dengan `<` dan `>` seperti
`compare_ints`. Untuk nilai `double`, `x - y` salah bahkan tanpa
overflow: selisih 0.5 yang diubah menjadi `int` adalah 0.
:::

::: try-this
Tulis `int compare_last_digit(const void *a, const void *b)` untuk
`exercises/27/06-qsort.c`, yang mengurutkan angka berdasarkan digit
terakhirnya (`x % 10`), lalu urutkan dengannya. Angka dengan digit
terakhir yang sama boleh keluar dengan urutan apa pun: `qsort` tidak
menjanjikan urutan asli elemen-elemen yang sama tetap terjaga.
:::

## Array dua dimensi dan pointer

Array dua dimensi adalah array berisi baris (Bab 23). Baris-barisnya
terletak berurutan di memori, dan setiap baris adalah array tersendiri.
Jadi `points[1]` adalah sebuah `int[4]`, yang meluruh seperti array
lain: menjadi pointer ke elemen pertamanya, `&points[1][0]`. Fungsi yang
ditulis untuk array `int` biasa karena itu bisa bekerja pada satu
baris. Ini `exercises/27/07-grid.c`:

```c
// Chapter 27 example: a 2D array is an array of rows. Its name becomes
// a pointer to the first row, and the rows lie one after the other.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grid exercises/27/07-grid.c
// Run:     ./grid

#include <stdio.h>

int row_total(const int *row, size_t cols) {
    int total = 0;
    for (size_t col = 0; col < cols; col++) {
        total += row[col];
    }
    return total;
}

int main(void) {
    int points[3][4] = {
        {5, 3, 8, 2},
        {7, 7, 1, 6},
        {4, 9, 3, 5}
    };
    size_t rows = sizeof(points) / sizeof(points[0]);
    size_t cols = sizeof(points[0]) / sizeof(points[0][0]);

    for (size_t row = 0; row < rows; row++) {
        printf("Row %zu starts at %p, total %d\n",
               row, (void *) points[row], row_total(points[row], cols));
    }
    printf("sizeof(points[0]): %zu\n", sizeof(points[0]));
    return 0;
}
```

Satu kali jalan:

    Row 0 starts at 0x7ffd3cb77d60, total 18
    Row 1 starts at 0x7ffd3cb77d70, total 21
    Row 2 starts at 0x7ffd3cb77d80, total 21
    sizeof(points[0]): 16

Baris-barisnya dimulai dengan jarak 16 byte (`...60`, `...70`, `...80`):
satu baris berisi 4 `int` masing-masing 4 byte.
`row_total(points[row], cols)` mengirim satu baris sebagai array `int`
biasa.

Nama `points` sendiri juga meluruh, menjadi pointer ke elemen
pertamanya, yaitu satu baris utuh. Tipenya `int (*)[4]`, "pointer ke
array berisi 4 `int`". Karena itulah fungsi yang menerima seluruh tabel
harus menyebut jumlah kolomnya, `int points[][4]`: parameternya
sebenarnya `int (*points)[4]`, dan `points + 1` harus tahu bahwa ia
melompati satu baris berisi 4. Kamu jarang menulis bentuk `(*)[4]`
sendiri, tapi kamu akan melihatnya di pesan GCC, seperti di warning
`char (*)[20]` di atas.

## PR

File PR ada di `exercises/27/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan. Ganti bagian `TODO` dengan kodemu sendiri.

::: homework
### Soal 1 — Jumlah sebuah rentang

Buka `exercises/27/homework/01-range-sum.c`. Tulis
`int sum_range(const int *start, const int *end)`, yang menjumlahkan
elemen dari `start` sampai, tapi tidak termasuk, `end`. Telusuri dengan
pointer, tanpa indeks:

    Whole week: 35
    Days 3 to 5: 16
    Empty range: 0

### Soal 2 — Membalik di tempat

Buka `exercises/27/homework/02-reverse.c`. Tulis
`void reverse(int *values, size_t count)` dengan dua pointer, satu dari
setiap ujung, yang saling menukar dan bergerak mendekat sampai bertemu:

    1 2 3 4 5 -> 5 4 3 2 1
    10 20 30 40 -> 40 30 20 10
    7 -> 7

### Soal 3 — Mengurutkan harga

Buka `exercises/27/homework/03-sort-prices.c`. Tulis
`int compare_doubles(const void *a, const void *b)` dan urutkan
harga-harganya dengan `qsort`, termurah lebih dulu:

    Sorted: 0.45 0.99 1.20 1.25 2.25 3.80 4.00
    Cheapest three: 0.45 0.99 1.20
    Most expensive: 4.00

### Soal 4 — Cari lalu ubah

Buka `exercises/27/homework/04-find.c`. Tulis
`int *find_first(int *values, size_t count, int target)`, yang
mengembalikan pointer ke elemen pertama yang cocok, atau `NULL`. Pakai
pointer itu untuk mencetak indeksnya dan mengubah elemennya menjadi 0:

    64 found at index 2
    100 not found
    [70, 82, 0, 64, 58, 64]

### Tantangan — Mengurutkan kata

Buka `exercises/27/homework/05-sort-words.c`. Urutkan array `char` dua
dimensi berisi kata-kata dengan `qsort`, pertama menurut abjad, lalu
menurut panjang dengan kata yang sama panjang tetap urut abjad:

    Alphabetical: apple fig kiwi lemon mango pear plum
    By length: fig kiwi pear plum apple lemon mango
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](27-pointers-and-arrays-solutions.html).
